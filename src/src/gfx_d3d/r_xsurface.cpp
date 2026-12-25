/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
// XSurface vertex and triangle access.
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math_inlines.h"
#include "../universal/com_pack.h"
#include "../xanim/xmodel.h"
#include "r_xsurface.h"

int marker_r_xsurface;


/*
=============
XSurfaceGetNumVerts
=============
*/
int XSurfaceGetNumVerts(const XSurface *surface)
{
	return surface->vertCount;
}

/*
=============
XSurfaceGetNumTris
=============
*/
int XSurfaceGetNumTris(const XSurface *surface)
{
	return surface->triCount;
}

/*
=============
XSurfaceGetTris
=============
*/
void XSurfaceGetTris(const XSurface *surface, unsigned short *dstIndices, unsigned short baseVertex)
{
	if (!baseVertex)
	{
		memcpy(dstIndices, surface->triIndices, 3 * sizeof(dstIndices[0]) * surface->triCount);
		return;
	}
	// triCount is even and the index arrays are aligned.
	const unsigned int *source = (const unsigned int *)surface->triIndices;
	unsigned int *destination = (unsigned int *)dstIndices;
	unsigned int packedBase = baseVertex | ((unsigned int)baseVertex << 16);
	int pairs = surface->triCount >> 1;
	do
	{
		destination[0] = source[0] + packedBase;
		destination[1] = source[1] + packedBase;
		destination[2] = source[2] + packedBase;
		destination += 3;
		source += 3;
	} while (--pairs);
}

/*
=============
XSurfaceGetVerts
=============
*/
void XSurfaceGetVerts(const XSurface *surface, float *xyz, float *texCoords, float *normals)
{
	const GfxPackedVertex *vertex = surface->verts0;
	for (int count = surface->vertCount; count; --count, ++vertex, xyz += 3)
	{
		if (normals)
		{
			Vec3UnpackUnitVec(vertex->normal, normals);
			normals += 3;
		}
		if (texCoords)
		{
			Vec2UnpackTexCoords(vertex->texCoord, texCoords);
			texCoords += 2;
		}
		Vec3Copy(vertex->xyz, xyz);
	}
}

/*
=============
XSurfaceTransferPosition
=============
*/
inline void XSurfaceTransferPosition(GfxPackedVertex *out, const XVertexInfo_s *v)
{
	Vec3Copy(v->offset, out->xyz);
}

/*
=============
XSurfaceTransferTexCoord
=============
*/
inline void XSurfaceTransferTexCoord(GfxPackedVertex *out, const XVertexInfo_s *v, const float *texCoordAv)
{
	float texCoord[2];

	texCoord[0] = v->texCoordX - texCoordAv[0];
	texCoord[1] = v->texCoordY - texCoordAv[1];
	out->texCoord = Vec2PackTexCoords(texCoord);
}

/*
=============
XSurfaceTransferColor
=============
*/
inline void XSurfaceTransferColor(GfxPackedVertex *out, const XVertexInfo_s *v)
{
	out->color.packed = v->color.packed;
}

/*
=============
XSurfaceTransfer
=============
*/
void XSurfaceTransfer(
	const XVertexBuffer *surfVerts,
	GfxPackedVertex *verts0,
	GfxPackedVertex *verts1,
	int vertCount)
{
	float texCoordAv[2];
	const XVertexInfo_s *v;

	v = &surfVerts->v;
	iassert(vertCount);
	{
		bool texCoordUnitRange[2];

		texCoordAv[0] = 0.0f;
		texCoordAv[1] = 0.0f;
		texCoordUnitRange[0] = true;
		texCoordUnitRange[1] = true;
		for (int vertIndex = 0; vertIndex < vertCount; ++vertIndex)
		{
			texCoordAv[0] += v->texCoordX;
			texCoordAv[1] += v->texCoordY;
			if (v->texCoordX < 0.0f || v->texCoordX > 1.0f)
			{
				texCoordUnitRange[0] = false;
			}
			if (v->texCoordY < 0.0f || v->texCoordY > 1.0f)
			{
				texCoordUnitRange[1] = false;
			}
		}

		const float texCoordScale = 1.0f / (float)vertCount;
		texCoordAv[0] *= texCoordScale;
		texCoordAv[1] *= texCoordScale;
		if (texCoordUnitRange[0])
		{
			texCoordAv[0] = 0.0f;
		}
		else
		{
			texCoordAv[0] = RadFloatFloor(texCoordAv[0] + 0.5f);
		}
		if (texCoordUnitRange[1])
		{
			texCoordAv[1] = 0.0f;
		}
		else
		{
			texCoordAv[1] = RadFloatFloor(texCoordAv[1] + 0.5f);
		}
	}

	for (int vertIndex = 0; vertIndex < vertCount; ++vertIndex)
	{
		float binormal[3];

		XSurfaceTransferPosition(&verts0[vertIndex], v);
		unsigned char *binormalColor = (unsigned char *)&verts0[vertIndex].binormalSign;
		const float *normal = v->normal;
		const float *tangent = v->tangent;
		const float *binorm = v->binormal;
		Vec3Cross(normal, tangent, binormal);
		const float signValue = I_fsel(Vec3Dot(binorm, binormal), 1.0f, -1.0f);
		verts0[vertIndex].binormalSign = signValue;
		const PackedUnitVec packedNormal = Vec3PackUnitVec(normal);
		memcpy(&verts1[vertIndex].normal, &packedNormal, sizeof(packedNormal));
		XSurfaceTransferColor(&verts1[vertIndex], v);
		binormalColor[0] = v->color.array[2];
		binormalColor[1] = v->color.array[1];
		binormalColor[2] = v->color.array[0];
		XSurfaceTransferTexCoord(&verts1[vertIndex], v, texCoordAv);
		verts1[vertIndex].tangent.packed = Vec3PackUnitVec(tangent).packed;
		surfVerts = (const XVertexBuffer *)(&surfVerts->w[v->numWeights]);
		v = &surfVerts->v;
	}
}
