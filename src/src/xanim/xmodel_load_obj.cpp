/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <float.h>
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "dobj.h"
#include "xmodel.h"
#include "../gfx_d3d/r_xsurface.h"
#include "../universal/assertive.h"
#include "../script/scr_stringlist.h"
#include "dobj_skel_inlines.h"
#include "../universal/surfaceflags.h"
#include "../../common/cmdlib.h"

#include "xmodel_pieces.h"

struct XModelSurfs
{
	XSurface *surfs;
	int partBits[4];
};
struct XModelConfigEntry
{
	char filename[1024];
	float dist;
};
struct XModelConfig
{
	XModelConfigEntry entries[MAX_LODS];
	float mins[3], maxs[3];
	int collLod;
	byte flags;
	char physicsPresetFilename[1024], physicsConstraintsFilename[1024];
};

#define RadFloatFloor floorf

int Com_IsLegacyXModelName(const char *name);
void XModelReadSurface(XModel *model, const unsigned char **pos, void *(*alloc)(int), XSurface *surface, int surfaceIndex);
void XModelPartsSetData(const char *name, XModelPartsLoad *modelParts, void *(*alloc)(int));
XModelPartsLoad *XModelPartsFindData(const char *name);
void XModelSurfsSetData(const char *name, XModelSurfs *modelSurfs, void *(*alloc)(int));
XModelSurfs *XModelSurfsFindData(const char *name);
void XModelSetSModelCacheForLod(XModel *model, unsigned int lodIndex, unsigned int surfIndex, unsigned int smcAllocBits);

#define XMODEL_VERSION 25

extern "C" int FS_ReadFile(const char *, void **);
extern "C" void FS_FreeFile(void *buffer);
XModel *R_RegisterModel(const char *name);
Material *Material_RegisterHandle(const char *name, int imageTrack);
PhysPreset *PhysPresetPrecache(const char *name, void *(*alloc)(int));
PhysConstraints *PhysConstraintsPrecache(const char *name, void *(*alloc)(int));
PhysGeomList *XModel_LoadPhysicsCollMap(const char *name, bool use_phys_collmaps, void *(*alloc)(int));

/*
=============
MatrixTransformVectorQuatTransInternal
=============
*/
inline void MatrixTransformVectorQuatTransInternal(const float *vector, const DObjAnimMat *pose, float *out)
{
	float axis[3][3];
	LocalConvertQuatToMat(pose, axis);
	out[0] = vector[0] * axis[0][0] + vector[1] * axis[1][0] + vector[2] * axis[2][0] + pose->trans[0];
	out[1] = vector[0] * axis[0][1] + vector[1] * axis[1][1] + vector[2] * axis[2][1] + pose->trans[1];
	out[2] = vector[0] * axis[0][2] + vector[1] * axis[1][2] + vector[2] * axis[2][2] + pose->trans[2];
}

/*
=============
ConsumeShort / ConsumeUShort / ConsumeInt / ConsumeFloat
=============
*/
static inline short ConsumeShort(const byte **position)
{
	union SerializedValue
	{
		short value;
		byte bytes[sizeof(short)];
	} read;
	memcpy(read.bytes, *position, sizeof(short));
	*position += sizeof(short);
	return read.value;
}

static inline unsigned short ConsumeUShort(const byte **position)
{
	union SerializedValue
	{
		unsigned short value;
		byte bytes[sizeof(unsigned short)];
	} read;
	memcpy(read.bytes, *position, sizeof(unsigned short));
	*position += sizeof(unsigned short);
	return read.value;
}

static inline int ConsumeInt(const byte **position)
{
	union SerializedValue
	{
		int value;
		byte bytes[sizeof(int)];
	} read;
	memcpy(read.bytes, *position, sizeof(int));
	*position += sizeof(int);
	return read.value;
}

static inline float ConsumeFloat(const byte **position)
{
	union SerializedValue
	{
		float value;
		byte bytes[sizeof(float)];
	} read;
	memcpy(read.bytes, *position, sizeof(float));
	*position += sizeof(float);
	return read.value;
}

/*
=============
XModelPieces_CountLoadedModels
=============
*/
// Dead-code reconstruction (not original source)
int XModelPieces_CountLoadedModels( const XModelPieces *pieces )
{
	int i;
	int loaded;

	if ( !pieces || !pieces->pieces || pieces->numpieces <= 0 )
		return 0;
	loaded = 0;
	for ( i = 0; i < pieces->numpieces; i++ )
	{
		if ( pieces->pieces[i].model )
			loaded++;
	}
	return loaded;
}

/*
=============
ConsumeQuatNoSwap
=============
*/
static void ConsumeQuatNoSwap(const byte **position, short *quaternion)
{
	quaternion[0] = ConsumeShort(position);
	quaternion[1] = ConsumeShort(position);
	quaternion[2] = ConsumeShort(position);
	int q0 = quaternion[0];
	int q1 = quaternion[1];
	int q2 = quaternion[2];
	int q3 = 32767 * 32767 - q2 * q2 - q1 * q1 - q0 * q0;
	if (q3 > 0)
	{
		const float rounded = ::sqrt((float)q3) + 0.5;
		q3 = (int)RadFloatFloor(rounded);
	}
	else
		q3 = 0;
	iassert(q3 == (short)q3);
	quaternion[3] = (short)q3;
}

/*
=============
XModelCalcBasePose
=============
*/
static void XModelCalcBasePose(XModelPartsLoad *parts)
{
	float tempQuat[4];
	unsigned char *parentList = parts->parentList;
	const int numBones = parts->numBones;
	short *quats = parts->quats;
	float *trans = parts->trans;
	DObjAnimMat *quatTrans = parts->baseMat;
	int remaining;

	for (remaining = parts->numRootBones; remaining; --remaining, ++quatTrans)
	{
		Vec3Set(quatTrans->quat, 0.0f, 0.0f, 0.0f);
		quatTrans->quat[3] = 1.0f;
		Vec3Set(quatTrans->trans, 0.0f, 0.0f, 0.0f);
		quatTrans->transWeight = 2.0f;
	}

	for (remaining = numBones - parts->numRootBones; remaining;
	     --remaining, quats += 4, trans += 3, ++quatTrans, ++parentList)
	{
		tempQuat[0] = quats[0] * (1.0f / 32767.0f);
		tempQuat[1] = quats[1] * (1.0f / 32767.0f);
		tempQuat[2] = quats[2] * (1.0f / 32767.0f);
		tempQuat[3] = quats[3] * (1.0f / 32767.0f);
		QuatMultiply(tempQuat, quatTrans[-*parentList].quat, quatTrans->quat);

		SkelSetQuatWeight(quatTrans);

		MatrixTransformVectorQuatTransInternal(
		    trans, &quatTrans[-*parentList], quatTrans->trans);
	}
}

/*
=============
IteratePointKMeans
=============
*/
static unsigned int IteratePointKMeans(const float points[][3], unsigned int pointCount, float samples[][3], unsigned int sampleCount, float *maxMoveSq)
{
	float newMeans[16][3];
	unsigned int newCounts[16];
	vassert(sampleCount <= ARRAY_COUNT(newMeans), "%i, %i", sampleCount, ARRAY_COUNT(newMeans));
	memset(newMeans, 0, sampleCount * sizeof(newMeans[0]));
	memset(newCounts, 0, sampleCount * sizeof(newCounts[0]));
	unsigned int meanIndex;
	for (unsigned int pointIndex = 0; pointIndex < pointCount; ++pointIndex)
	{
		float delta[3];
		Vec3Sub(samples[0], points[pointIndex], delta);
		float bestDistSq = Vec3LengthSq(delta);
		unsigned int bestIndex = 0;
		for (meanIndex = 1; meanIndex < sampleCount; ++meanIndex)
		{
			float delta[3];
			Vec3Sub(samples[meanIndex], points[pointIndex], delta);
			float distSq = Vec3LengthSq(delta);
			if (distSq < bestDistSq)
			{
				bestDistSq = distSq;
				bestIndex = meanIndex;
			}
		}
		Vec3Add(newMeans[bestIndex], points[pointIndex], newMeans[bestIndex]);
		++newCounts[bestIndex];
	}
	*maxMoveSq = 0;
	unsigned int usedCount = 0;
	for (meanIndex = 0; meanIndex < sampleCount; ++meanIndex)
	{
		if ((float)newCounts[meanIndex] != 0.0f)
		{
			float newMean[3];
			Vec3Scale(newMeans[meanIndex], 1.0f / (float)newCounts[meanIndex], newMean);
			float delta[3];
			Vec3Sub(samples[meanIndex], newMean, delta);
			float moveSq = Vec3LengthSq(delta);
			if (*maxMoveSq < moveSq)
				*maxMoveSq = moveSq;
			Vec3Copy(newMean, samples[usedCount]);
			++usedCount;
		}
	}
	iassert(usedCount);
	return usedCount;
}

/*
=============
XModelPartsLoadFile
=============
*/
static XModelPartsLoad *XModelPartsLoadFile(
	XModel *model, const char *name, void *(*alloc)(int))
{
	char filename[64];
	unsigned char *buf;
	if (Com_sprintf(filename, sizeof(filename), "xmodelparts/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", filename);
		return 0;
	}

	const int fileSize = FS_ReadFile(filename, (void **)(&buf));
	if (fileSize < 0)
	{
		iassert(!buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelparts '%s' not found\n", name);
		return 0;
	}
	if (!fileSize)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelparts '%s' has 0 length\n", name);
		FS_FreeFile(buf);
		return 0;
	}
	iassert(buf);

	const byte *pos = buf;
	const short version = ConsumeShort(&pos);
	if (version != XMODEL_VERSION)
	{
		FS_FreeFile(buf);
		Com_PrintError(
		    CON_CHANNEL_ANIM, "ERROR: xmodelparts '%s' out of date (version %d, expecting %d).\n",
		    name, version, XMODEL_VERSION);
		return 0;
	}

	const short numChildBones = ConsumeShort(&pos);
	const int numRootBones = ConsumeShort(&pos);
	const int numBones = numRootBones + numChildBones;
	unsigned short *boneNames = (unsigned short *)alloc(2 * numBones);
	model->memUsage += 2 * numBones;
	if (numBones >= DOBJ_MAX_PARTS)
	{
		FS_FreeFile(buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' has more than %d bones\n", name, DOBJ_MAX_PARTS - 1);
		return 0;
	}

	const int parentListBytes = numChildBones;
	unsigned char *parentList = parentListBytes
	                                ? (unsigned char *)alloc(parentListBytes)
	                                : 0;
	model->memUsage += parentListBytes;
	XModelPartsLoad *modelParts = (XModelPartsLoad *)alloc(sizeof(XModelPartsLoad));
	model->memUsage += sizeof(XModelPartsLoad);
	modelParts->parentList = parentList;
	modelParts->boneNames = boneNames;
	int allocationSize = sizeof(DObjAnimMat) * numBones;
	modelParts->baseMat = (DObjAnimMat *)alloc(allocationSize);
	model->memUsage += allocationSize;
	if (numChildBones)
	{
		modelParts->quats = (short *)alloc(8 * numChildBones);
		model->memUsage += 8 * numChildBones;
		allocationSize = 16 * numChildBones;
		modelParts->trans = (float *)alloc(allocationSize);
		model->memUsage += allocationSize;
	}
	else
	{
		modelParts->quats = 0;
		modelParts->trans = 0;
	}
	modelParts->partClassification = (unsigned char *)alloc(numBones);
	model->memUsage += numBones;
	modelParts->numBones = (unsigned char)numBones;
	modelParts->numRootBones = (unsigned char)numRootBones;
	iassert(modelParts->numBones == numBones);
	iassert(modelParts->numRootBones == numRootBones);

	short *quats = modelParts->quats;
	float *trans = modelParts->trans;
	int i;
	for (i = numRootBones; i < numBones; ++i)
	{
		const unsigned int index = *pos++;
		iassert(index >= 0);
		iassert(index < i);
		*parentList = (unsigned char)(i - index);
		iassert(i - index == *parentList);
		trans[0] = ConsumeFloat(&pos);
		trans[1] = ConsumeFloat(&pos);
		trans[2] = ConsumeFloat(&pos);
		ConsumeQuatNoSwap(&pos, quats);
		quats += 4;
		trans += 3;
		++parentList;
	}
	for (i = 0; i < numBones; ++i)
	{
		const char *boneName = (const char *)pos;
		const unsigned int length = strlen(boneName) + 1;
		boneNames[i] = (unsigned short)SL_GetStringOfSize(boneName, 0, length, MT_TYPE_MODEL_PART);
		pos += length;
	}
	memcpy(modelParts->partClassification, pos, numBones);
	pos += numBones;
	const bool useBones = *pos++ != 0;
	FS_FreeFile(buf);
	XModelCalcBasePose(modelParts);
	if (!useBones)
		memset(modelParts->trans, 0, 16 * numChildBones);
	return modelParts;
}

/*
=============
XModelLoadConfigFile
=============
*/
static bool XModelLoadConfigFile(const char *name, const byte **pos, XModelConfig *config)
{
	const short version = ConsumeShort(pos);
	if (version != XMODEL_VERSION)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' out of date (version %d, expecting %d).\n",
		               name, version, XMODEL_VERSION);
		return false;
	}
	config->flags = **pos;
	++*pos;
	config->mins[0] = ConsumeFloat(pos);
	config->mins[1] = ConsumeFloat(pos);
	config->mins[2] = ConsumeFloat(pos);
	config->maxs[0] = ConsumeFloat(pos);
	config->maxs[1] = ConsumeFloat(pos);
	config->maxs[2] = ConsumeFloat(pos);
	strcpy(config->physicsPresetFilename, (const char *)(*pos));
	*pos += strlen((const char *)(*pos)) + 1;
	strcpy(config->physicsConstraintsFilename, (const char *)(*pos));
	*pos += strlen((const char *)(*pos)) + 1;
	for (int lod = 0; lod < MAX_LODS; ++lod)
	{
		config->entries[lod].dist = ConsumeFloat(pos);
		strcpy(config->entries[lod].filename, (const char *)(*pos));
		*pos += strlen((const char *)(*pos)) + 1;
	}
	config->collLod = ConsumeInt(pos);
	return true;
}

/*
=============
XModelLoadCollData
=============
*/
static void XModelLoadCollData(
	const byte **pos, XModel *model, void *(*alloc)(int), const char *name)
{
	iassert(!model->contents);
	float plane[4], svec[4], tvec[4];
	model->numCollSurfs = ConsumeInt(pos);
	if (model->numCollSurfs)
	{
		model->collSurfs = (XModelCollSurf_s *)alloc(sizeof(XModelCollSurf_s) * model->numCollSurfs);
		for (int surfIndex = 0; surfIndex < model->numCollSurfs; ++surfIndex)
		{
			XModelCollSurf_s *surf = &model->collSurfs[surfIndex];
			const int numCollTris = ConsumeInt(pos);
			iassert(numCollTris);
			surf->numCollTris = numCollTris;
			surf->collTris = (XModelCollTri_s *)alloc(sizeof(XModelCollTri_s) * numCollTris);
			for (int triIndex = 0; triIndex < numCollTris; ++triIndex)
			{
				plane[0] = ConsumeFloat(pos);
				plane[1] = ConsumeFloat(pos);
				plane[2] = ConsumeFloat(pos);
				plane[3] = ConsumeFloat(pos);
				vassert((I_fabs(Vec3Length(plane) - 1.0f) < 0.01f), "(name) = %s", name);
				svec[0] = ConsumeFloat(pos);
				svec[1] = ConsumeFloat(pos);
				svec[2] = ConsumeFloat(pos);
				svec[3] = ConsumeFloat(pos);
				tvec[0] = ConsumeFloat(pos);
				tvec[1] = ConsumeFloat(pos);
				tvec[2] = ConsumeFloat(pos);
				tvec[3] = ConsumeFloat(pos);
				XModelCollTri_s *tri = &surf->collTris[triIndex];
				Vec4Copy(plane, tri->plane);
				Vec4Copy(svec, tri->svec);
				Vec4Copy(tvec, tri->tvec);
			}
			surf->mins[0] = ConsumeFloat(pos) - 0.001f;
			surf->mins[1] = ConsumeFloat(pos) - 0.001f;
			surf->mins[2] = ConsumeFloat(pos) - 0.001f;
			surf->maxs[0] = ConsumeFloat(pos) + 0.001f;
			surf->maxs[1] = ConsumeFloat(pos) + 0.001f;
			surf->maxs[2] = ConsumeFloat(pos) + 0.001f;
			surf->boneIdx = ConsumeInt(pos);
			surf->contents = ConsumeInt(pos) & ~(CONTENTS_TRANSLUCENT | CONTENTS_NONCOLLIDING);
			iassert(!surf->contents || (surf->boneIdx >= 0));
			surf->surfFlags = ConsumeInt(pos);
			model->contents |= surf->contents;
		}
	}
	else
	{
		iassert(!model->collSurfs);
	}
}

/*
=============
XModel_HasValidCollLod
=============
*/
// Dead-code reconstruction (not original source)
bool XModel_HasValidCollLod( const XModel *model )
{
	if ( !model || model->numCollSurfs <= 0 )
		return false;
	return model->collLod >= 0 && model->collLod < model->numLods;
}

/*
=============
XModel_CountPartChildBones
=============
*/
// Dead-code reconstruction (not original source)
int XModel_CountPartChildBones( const XModelPartsLoad *parts )
{
	if ( !parts || parts->numBones < parts->numRootBones )
		return 0;
	return parts->numBones - parts->numRootBones;
}

/*
=============
XModelPartsPrecache
=============
*/
static XModelPartsLoad *XModelPartsPrecache(XModel *model, const char *name, void *(*alloc)(int))
{
	XModelPartsLoad *parts = XModelPartsFindData(name);
	if (parts)
		return parts;
	parts = XModelPartsLoadFile(model, name, alloc);
	if (!parts)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: Cannot find xmodelparts '%s'.\n", name);
		return 0;
	}
	XModelPartsSetData(name, parts, alloc);
	return parts;
}

/*
=============
XModelCopyXModelParts
=============
*/
void XModelCopyXModelParts(const XModelPartsLoad *modelParts, XModel *model)
{
	model->numBones = modelParts->numBones;
	model->numRootBones = modelParts->numRootBones;
	model->boneNames = modelParts->boneNames;
	model->parentList = modelParts->parentList;
	model->quats = modelParts->quats;
	model->trans = modelParts->trans;
	model->partClassification = modelParts->partClassification;
	model->baseMat = modelParts->baseMat;
}

/*
=============
R_GetXModelBounds
=============
*/
void R_GetXModelBounds(XModel *model, const float axis[3][3], float mins[3], float maxs[3])
{
	Vec3Set(mins, FLT_MAX, FLT_MAX, FLT_MAX);
	Vec3Set(maxs, -FLT_MAX, -FLT_MAX, -FLT_MAX);
	XSurface *surfaces;
	int surfaceCount = XModelGetSurfaces(model, &surfaces, 0);
	iassert(surfaceCount > 0);
	float (*verts)[3] = (float (*)[3])Hunk_AllocateTempMemoryInternal(32768 * 3 * sizeof(float));
	for (int surfIndex = 0; surfIndex < surfaceCount; ++surfIndex)
	{
		XSurface *surface = &surfaces[surfIndex];
		int vertCount = XSurfaceGetNumVerts(surface);
		iassert(vertCount > 0);
		XSurfaceGetVerts(surface, verts[0], 0, 0);
		for (int vertIndex = 0; vertIndex < vertCount; ++vertIndex)
			for (int component = 0; component < 3; ++component)
			{
				float coordinate = verts[vertIndex][0] * axis[0][component] + verts[vertIndex][1] * axis[1][component] + verts[vertIndex][2] * axis[2][component];
				if (mins[component] > coordinate)
					mins[component] = coordinate;
				if (maxs[component] < coordinate)
					maxs[component] = coordinate;
			}
	}
	Hunk_FreeTempMemory(verts);
}

/*
=============
XModelGetFlags
=============
*/
unsigned char XModelGetFlags(const XModel *model)
{
	return model->flags;
}

/*
=============
XModelPiecesLoadFile
=============
*/
XModelPieces *XModelPiecesLoadFile(const char *name, void *(*alloc)(int))
{
	char filename[64];
	char pieceName[64];
	if (Com_sprintf(filename, sizeof(filename), "xmodelpieces/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", filename);
		return 0;
	}
	unsigned char *buffer;
	const int length = FS_ReadFile(filename, (void **)(&buffer));
	if (length < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelpieces '%s' not found\n", name);
		return 0;
	}
	if (!length)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelpieces '%s' has 0 length\n", name);
		FS_FreeFile(buffer);
		return 0;
	}
	const unsigned char *readCursor = buffer;
	const int version = ConsumeShort(&readCursor);
	if (version != 1)
	{
		FS_FreeFile(buffer);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelpieces '%s' out of date (version %d, expecting %d).\n", name, version, 1);
		return 0;
	}
	XModelPieces *modelPieces = (XModelPieces *)alloc(sizeof(XModelPieces));
	modelPieces->numpieces = ConsumeShort(&readCursor);
	modelPieces->pieces = (XModelPiece *)alloc(sizeof(XModelPiece) * modelPieces->numpieces);
	for (int i = 0; i < modelPieces->numpieces; ++i)
	{
		XModelPiece *piece = &modelPieces->pieces[i];
		const int nameLength = strlen((const char *)readCursor) + 1;
		if (nameLength > (int)sizeof(pieceName))
		{
			Com_PrintError(CON_CHANNEL_ANIM, "ERROR: piecename '%s' too long\n", readCursor);
			FS_FreeFile(buffer);
			return 0;
		}
		strcpy(pieceName, (const char *)readCursor);
		readCursor += nameLength;
		piece->model = R_RegisterModel(pieceName);
		if (!piece->model)
		{
			Com_PrintError(CON_CHANNEL_ERROR, "ERROR: xmodel piece '%s' missing from pieces model 's%'\n", pieceName, filename);
			FS_FreeFile(buffer);
			return 0;
		}
		piece->offset[0] = ConsumeFloat(&readCursor);
		piece->offset[1] = ConsumeFloat(&readCursor);
		piece->offset[2] = ConsumeFloat(&readCursor);
	}
	FS_FreeFile(buffer);
	return modelPieces;
}

/*
=============
XModelCalcBaseBounds
=============
*/
int XModelCalcBaseBounds(const XModel *model, const float axis[3][3], float mins[3], float maxs[3])
{
	if (!model->numCollSurfs)
	{
		assert(!model->contents);
		return 0;
	}
	mins[0] = FLT_MAX;
	mins[1] = FLT_MAX;
	mins[2] = FLT_MAX;
	maxs[0] = -FLT_MAX;
	maxs[1] = -FLT_MAX;
	maxs[2] = -FLT_MAX;
	for (int i = 0; i < model->numCollSurfs; ++i)
	{
		const XModelCollSurf_s *surf = &model->collSurfs[i];
		for (int corner = 0; corner < 8; ++corner)
		{
			float localPt[3], worldPt[3];
			localPt[0] = (corner & 1) ? surf->mins[0] : surf->maxs[0];
			localPt[1] = (corner & 2) ? surf->mins[1] : surf->maxs[1];
			localPt[2] = (corner & 4) ? surf->mins[2] : surf->maxs[2];
			MatrixTransformVector(localPt, axis, worldPt);
			for (int j = 0; j < 3; ++j)
			{
				if (mins[j] > worldPt[j])
					mins[j] = worldPt[j];
				if (maxs[j] < worldPt[j])
					maxs[j] = worldPt[j];
			}
		}
	}
	return 1;
}

/*
=============
XModelReadSurfaces
=============
*/
static void XModelReadSurfaces(XModel *model, const char *name, XModelSurfs *surfaces, int partBits[4], int count, const byte **position, void *(*alloc)(int))
{
	XSurface *surfaceBase = surfaces->surfs;
	int baseTriIndex = 0;
	int baseVertIndex = 0;
	for (int i = 0; i < count; ++i)
	{
		XSurface *surface = &surfaceBase[i];
		XModelReadSurface(model, position, alloc, surface, i);
		partBits[0] |= surface->partBits[0];
		partBits[1] |= surface->partBits[1];
		partBits[2] |= surface->partBits[2];
		partBits[3] |= surface->partBits[3];
		surface->baseTriIndex = (unsigned short)baseTriIndex;
		surface->baseVertIndex = (unsigned short)baseVertIndex;
		baseTriIndex += surface->triCount;
		baseVertIndex += surface->vertCount;
	}
}

/*
=============
R_XModelSurfsLoadFile
=============
*/
static XModelSurfs *R_XModelSurfsLoadFile(
	XModel *model, const char *name, void *(*alloc)(int),
	short modelNumSurfs, const char *modelName)
{
	const byte *pos;
	char filename[64];
	unsigned char *buffer;
	if (Com_sprintf(filename, sizeof(filename), "xmodelsurfs/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", filename);
		return 0;
	}
	const int fileSize = FS_ReadFile(filename, (void **)(&buffer));
	if (fileSize < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelsurf '%s' not found\n", name);
		return 0;
	}
	if (!fileSize)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelsurf '%s' has 0 length\n", name);
		FS_FreeFile(buffer);
		return 0;
	}
	pos = buffer;
	const short version = ConsumeShort(&pos);
	if (version != XMODEL_VERSION)
	{
		FS_FreeFile(buffer);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelsurfs '%s' out of date (version %d, expecting %d).\n", name, version, XMODEL_VERSION);
		return 0;
	}
	const short numSurfs = ConsumeShort(&pos);
	if (numSurfs != modelNumSurfs)
	{
		FS_FreeFile(buffer);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: File conflict (between non-iwd and iwd file) on xmodelsurfs '%s' for xmodel '%s'.\n"
		               "Rename the export file to fix.\n",
		               name, modelName);
		return 0;
	}
	const int size = sizeof(XSurface) * modelNumSurfs + sizeof(XModelSurfs);
	XModelSurfs *modelSurfs = (XModelSurfs *)alloc(size);
	model->memUsage += size;
	modelSurfs->surfs = (XSurface *)(modelSurfs + 1);
	XModelReadSurfaces(model, name, modelSurfs, modelSurfs->partBits, modelNumSurfs, &pos, alloc);
	FS_FreeFile(buffer);
	return modelSurfs;
}

/*
=============
XModelSurfsPrecache
=============
*/
static int XModelSurfsPrecache(
	XModel *model, const char *name, void *(*alloc)(int),
	short numSurfs, const char *modelName, XModelSurfs *outSurfs)
{
	XModelSurfs *surfs = XModelSurfsFindData(name);
	if (surfs)
	{
		memcpy(outSurfs, surfs, sizeof(*outSurfs));
		return 1;
	}
	surfs = R_XModelSurfsLoadFile(model, name, alloc, numSurfs, modelName);
	if (!surfs)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: Cannot find 'xmodelsurfs '%s'.\n", name);
		return 0;
	}
	XModelSurfsSetData(name, surfs, alloc);
	memcpy(outSurfs, surfs, sizeof(*outSurfs));
	return 1;
}

/*
=============
XModelLoadFile
=============
*/
static XModel *XModelLoadFile(const char *name, void *(*alloc)(int), void *(*allocColl)(int))
{
	char path[64];
	char materialName[256];
	void *buf;
	const byte *pos;
	XModelConfig config;
	XModelSurfs loadedSurfs;
	float diff[3];
	float axis[3][3];

	if (Com_IsLegacyXModelName(name))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: Remove xmodel prefix from model name '%s'\n", name);
		return 0;
	}
	if (Com_sprintf(path, sizeof(path), "xmodel/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", path);
		return 0;
	}

	const int length = FS_ReadFile(path, &buf);
	if (length < 0)
	{
		iassert(!buf);
		if (strstr(name, "shadow"))
			return 0;
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' not found\n", name);
		return 0;
	}
	if (!length)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' has 0 length\n", name);
		FS_FreeFile(buf);
		return 0;
	}
	pos = (unsigned char *)buf;
	if (!XModelLoadConfigFile(name, &pos, &config))
	{
		FS_FreeFile(buf);
		return 0;
	}

	XModel *model = (XModel *)alloc(sizeof(XModel));
	model->memUsage = sizeof(XModel);
	XModelLoadCollData(&pos, model, allocColl, name);
	model->numLods = 0;
	const byte *surfaceNames = pos;
	int numsurfs = 0;
	for (int i = 0; i < MAX_LODS; ++i)
	{
		XModelLodInfo *info = &model->lodInfo[i];
		if (config.entries[i].filename[0])
		{
			iassert(i == model->numLods);
			++model->numLods;
			info->numsurfs = ConsumeUShort(&pos);
			numsurfs += info->numsurfs;
			for (int surface = 0; surface < info->numsurfs; ++surface)
			{
				const char *surfaceName = (const char *)pos;
				pos += strlen(surfaceName) + 1;
			}
		}
		info->dist = config.entries[i].dist != 0.0f ? config.entries[i].dist : 1000000.0f;
	}
	iassert(model->numLods);
	XModelPartsLoad *parts = XModelPartsPrecache(model, config.entries[0].filename, alloc);
	if (!parts)
	{
		FS_FreeFile(buf);
		return 0;
	}
	XModelCopyXModelParts(parts, model);
	const int numBones = model->numBones;
	XBoneInfo *boneInfos = (XBoneInfo *)alloc(sizeof(XBoneInfo) * numBones);
	model->memUsage += sizeof(XBoneInfo) * numBones;
	if (numBones > 0)
	{
		XBoneInfo *info = boneInfos;
		int bone = numBones;
		do
		{
			float *mins = info->bounds[0];
			mins[0] = ConsumeFloat(&pos);
			mins[1] = ConsumeFloat(&pos);
			mins[2] = ConsumeFloat(&pos);
			float *maxs = info->bounds[1];
			maxs[0] = ConsumeFloat(&pos);
			maxs[1] = ConsumeFloat(&pos);
			maxs[2] = ConsumeFloat(&pos);
			float *offset = info->offset;
			offset[0] = (mins[0] + maxs[0]) * 0.5;
			offset[1] = (mins[1] + maxs[1]) * 0.5;
			offset[2] = (mins[2] + maxs[2]) * 0.5;
			Vec3Sub(maxs, offset, diff);
			info->radiusSquared = Vec3LengthSq(diff);
			++info;
		} while (--bone);
	}
	model->boneInfo = boneInfos;
	model->lodRampType = XMODEL_LOD_RAMP_RIGID;
	pos = surfaceNames;
	iassert(config.entries[0].filename[0]);
	model->numsurfs = (unsigned char)numsurfs;
	iassert(model->numsurfs == numsurfs);
	model->surfs = (XSurface *)alloc(sizeof(XSurface) * numsurfs);
	model->materialHandles = (Material **)alloc(sizeof(Material *) * numsurfs);
	int surfIndex = 0;
	for (int i = 0; i < MAX_LODS; ++i)
	{
		XModelLodInfo *modelLodInfo = &model->lodInfo[i];
		if (!config.entries[i].filename[0])
			continue;
		pos += sizeof(unsigned short);
		if (!XModelSurfsPrecache(model, config.entries[i].filename, alloc,
		                         modelLodInfo->numsurfs, name, &loadedSurfs))
		{
			FS_FreeFile(buf);
			return 0;
		}
		memcpy(modelLodInfo->partBits, loadedSurfs.partBits, sizeof(modelLodInfo->partBits));
		modelLodInfo->surfIndex = (unsigned short)surfIndex;
		modelLodInfo->lod = (unsigned char)i;
		modelLodInfo->smcIndexPlusOne = 0;
		iassert(modelLodInfo->surfIndex == surfIndex);
		for (int surface = 0; surface < modelLodInfo->numsurfs; ++surface)
		{
			const char *material = (const char *)pos;
			pos += strlen(material) + 1;
			if (!strcmp(material, "$default"))
				material = "$default3d";
			Com_sprintf(materialName, sizeof(materialName), "%s%s", "mc/", material);
			model->materialHandles[surfIndex] = Material_RegisterHandle(materialName, 8);
			if (loadedSurfs.surfs[surface].deformed)
				model->lodRampType = XMODEL_LOD_RAMP_SKINNED;
			memcpy(&model->surfs[surfIndex], &loadedSurfs.surfs[surface], sizeof(XSurface));
			++surfIndex;
		}
	}
	iassert(surfIndex == numsurfs);
	Vec3Set(axis[0], 1.0f, 0.0f, 0.0f);
	Vec3Set(axis[1], 0.0f, 1.0f, 0.0f);
	Vec3Set(axis[2], 0.0f, 0.0f, 1.0f);
	R_GetXModelBounds(model, axis, model->mins, model->maxs);
	FS_FreeFile(buf);
	iassert(config.maxs[0] >= 0.0f);
	model->radius = config.maxs[0];
	model->collLod = (short)config.collLod;
	iassert(model->collLod < model->numLods);
	model->flags = config.flags;
	if (config.physicsPresetFilename[0])
		model->physPreset = PhysPresetPrecache(config.physicsPresetFilename, alloc);
	if (config.physicsConstraintsFilename[0])
		model->physConstraints = PhysConstraintsPrecache(config.physicsConstraintsFilename, alloc);
	model->physGeoms = XModel_LoadPhysicsCollMap(name, true, alloc);
	model->collmap = XModel_LoadPhysicsCollMap(name, false, alloc);
	return model;
}

/*
=============
XModelLoad
=============
*/
XModel *XModelLoad(const char *name, void *(*alloc)(int), void *(*allocColl)(int))
{
	return XModelLoadFile(name, alloc, allocColl);
}

/*
=============
XModel_ValidateNormalizedNormal
=============
*/
// Dead-code reconstruction (not original source)
bool XModel_ValidateNormalizedNormal(const float *normal)
{
	float lenSq = normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2];
	return I_fabs(lenSq) > 0.001f && I_fabs(lenSq - 1.0f) < 0.002f;
}

int marker_xmodel_load_obj;
