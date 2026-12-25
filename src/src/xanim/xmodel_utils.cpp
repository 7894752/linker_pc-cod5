/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "xmodel.h"
#include "../gfx_d3d/r_xsurface.h"
#include "dobj.h"
#include "../universal/assertive.h"

struct TestLod
{
	bool enabled;
	float dist;
};

static TestLod g_testLods[MAX_LODS] = { 0 };
int marker_xmodel_utils = 0;

const char *XModelGetName( const XModel *model )
{
	return model->name;
}

int XModelGetSurfaces( const XModel *model, XSurface **surfaces, int lod )
{
	const XModelLodInfo *info = &model->lodInfo[lod];
	*surfaces = model->surfs + info->surfIndex;
	return info->numsurfs;
}

const XModelLodInfo *XModelGetLodInfo( const XModel *model, int lod )
{
	return &model->lodInfo[lod];
}

unsigned int XModelGetLodNumSurfs( const XModel *model, int lod )
{
	return model->lodInfo[lod].numsurfs;
}

int XModelGetNumLods( const XModel *model )
{
	return model->numLods;
}

int XModelGetCollLod( const XModel *model )
{
	return model->collLod;
}

float XModelGetLodOutDist( const XModel *model )
{
	return model->lodInfo[model->numLods - 1].dist;
}

float XModelGetLodDist( const XModel *model, unsigned int lod )
{
	return model->lodInfo[lod].dist;
}

int XModelGetContents( const XModel *model )
{
	return model->contents;
}

void XModelSetSModelCacheForLod( XModel *model, unsigned int lod, unsigned int smcIndex, unsigned int smcAllocBits )
{
	model->lodInfo[lod].smcIndexPlusOne = (unsigned char)(smcIndex + 1);
	model->lodInfo[lod].smcAllocBits = (unsigned char)smcAllocBits;
}

int XModelNumBones( const XModel *model )
{
	return model->numBones;
}

int XModelGetBoneIndex(
	const XModel *model,
	unsigned int name,
	unsigned int offset,
	unsigned char *index )
{
	iassert( index );
	const unsigned int numBones = model->numBones;
	const unsigned short *boneNames = model->boneNames;
	iassert( numBones < DOBJ_MAX_PARTS );
	for ( unsigned int localBoneIndex = 0;
	      localBoneIndex < numBones;
	      ++localBoneIndex )
	{
		if ( name == boneNames[localBoneIndex] )
		{
			*index = localBoneIndex + offset;
			iassert( *index == offset + localBoneIndex );
			return 1;
		}
	}
	return 0;
}

const DObjAnimMat *XModelGetBasePose( const XModel *model )
{
	return model->baseMat;
}
