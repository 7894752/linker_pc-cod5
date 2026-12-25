/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../database/db_assettypes.h"

#define SMODEL_AABB_MIN_SPLIT_COUNT 8
#define SMODEL_BOXSIDE_BOTH 3

void R_GetXModelBounds( XModel *model, const float axis[3][3], float mins[3], float maxs[3] );
float XModelGetLodOutDist( const XModel *model );
void Vec3PackNormAxis( const float axis[3][3], float result[3][3] );

/*
=============
R_AllocStaticModels
=============
*/
void R_AllocStaticModels( GfxAabbTree *tree )
{
	if ( tree->smodelIndexCount )
	{
		unsigned short *smodelIndexes = (unsigned short *)Hunk_AllocAlignInternal( tree->smodelIndexCount * sizeof( unsigned short ), 4 );
		memcpy( smodelIndexes, tree->smodelIndexes, tree->smodelIndexCount * sizeof( unsigned short ) );
		tree->smodelIndexes = smodelIndexes;
	}
	GfxAabbTree *children = (GfxAabbTree *)((char *)tree + tree->childrenOffset);
	for ( int childIndex = 0; childIndex < tree->childCount; ++childIndex )
		R_AllocStaticModels( &children[childIndex] );
}

/*
=============
R_SortGfxAabbTreeChildren
=============
*/
static int R_SortGfxAabbTreeChildren( const GfxWorld *world, const float *mins, const float *maxs, unsigned short *staticModels, int staticModelCount )
{
	int childCount = 0;
	for ( int smodelChildIndex = 0; smodelChildIndex < staticModelCount; ++smodelChildIndex )
	{
		int smodelIndex = staticModels[smodelChildIndex];
		const GfxStaticModelInst *smodelInst = &world->dpvs.smodelInsts[smodelIndex];
		if ( smodelInst->mins[0] < mins[0] || smodelInst->mins[1] < mins[1] || smodelInst->mins[2] < mins[2]
			|| smodelInst->maxs[0] > maxs[0] || smodelInst->maxs[1] > maxs[1] || smodelInst->maxs[2] > maxs[2] )
			continue;
		{
			int smodelSwapIndex = staticModels[childCount];
			staticModels[childCount] = (unsigned short)smodelIndex;
			staticModels[smodelChildIndex] = (unsigned short)smodelSwapIndex;
			++childCount;
		}
	}
	return childCount < 2 ? 0 : childCount;
}

/*
=============
CompareStaticModels
=============
*/
static int __cdecl CompareStaticModels( const void *smodel0, const void *smodel1 )
{
	return *(const unsigned short *)smodel0 - *(const unsigned short *)smodel1;
}

/*
=============
R_SortGfxAabbTree
=============
*/
void R_SortGfxAabbTree( GfxWorld *world, GfxAabbTree *tree )
{
	qsort( tree->smodelIndexes, tree->smodelIndexCount, sizeof( unsigned short ), CompareStaticModels );
	if ( tree->childCount )
	{
		GfxAabbTree *children = (GfxAabbTree *)((char *)tree + tree->childrenOffset);
		for ( int childIndex = 0; childIndex < tree->childCount; ++childIndex )
			R_SortGfxAabbTree( world, &children[childIndex] );
		return;
	}

	float mins[3];
	float maxs[3];
	mins[0] = FLT_MAX;
	mins[1] = FLT_MAX;
	mins[2] = FLT_MAX;
	maxs[0] = -FLT_MAX;
	maxs[1] = -FLT_MAX;
	maxs[2] = -FLT_MAX;
	for ( int smodelIndexIter = 0; smodelIndexIter < tree->smodelIndexCount; ++smodelIndexIter )
	{
		const GfxStaticModelInst *smodelInst = &world->dpvs.smodelInsts[tree->smodelIndexes[smodelIndexIter]];
		for ( int j = 0; j < 3; ++j )
		{
			if ( mins[j] > smodelInst->mins[j] )
				mins[j] = smodelInst->mins[j];
			if ( maxs[j] < smodelInst->maxs[j] )
				maxs[j] = smodelInst->maxs[j];
		}
	}

	if ( !tree->surfaceCount )
	{
		Vec3Copy( mins, tree->mins );
		Vec3Copy( maxs, tree->maxs );
	}

	if ( tree->smodelIndexCount < SMODEL_AABB_MIN_SPLIT_COUNT )
		return;

	float middle[3];
	Vec3Add( mins, maxs, middle );
	Vec3Scale( middle, 0.5f, middle );

	float childMins[3];
	float childMaxs[3];
	int childCount[4];
	int smodelIndexCount = tree->smodelIndexCount;
	unsigned short *smodelIndexes = tree->smodelIndexes;

	Vec3Copy( mins, childMins );
	Vec3Copy( maxs, childMaxs );
	childMaxs[0] = middle[0];
	childCount[0] = R_SortGfxAabbTreeChildren( world, childMins, childMaxs, smodelIndexes, smodelIndexCount );
	smodelIndexCount -= childCount[0];
	smodelIndexes += childCount[0];

	Vec3Copy( mins, childMins );
	Vec3Copy( maxs, childMaxs );
	childMins[0] = middle[0];
	childCount[1] = R_SortGfxAabbTreeChildren( world, childMins, childMaxs, smodelIndexes, smodelIndexCount );
	smodelIndexCount -= childCount[1];
	smodelIndexes += childCount[1];

	Vec3Copy( mins, childMins );
	Vec3Copy( maxs, childMaxs );
	childMaxs[1] = middle[1];
	childCount[2] = R_SortGfxAabbTreeChildren( world, childMins, childMaxs, smodelIndexes, smodelIndexCount );
	smodelIndexCount -= childCount[2];
	smodelIndexes += childCount[2];

	Vec3Copy( mins, childMins );
	Vec3Copy( maxs, childMaxs );
	childMins[1] = middle[1];
	childCount[3] = R_SortGfxAabbTreeChildren( world, childMins, childMaxs, smodelIndexes, smodelIndexCount );
	smodelIndexCount -= childCount[3];

	int totalChildren = 0;
	for ( int i = 3; i >= 0; --i )
		totalChildren += (childCount[i] != 0);
	if ( !totalChildren )
		return;
	if ( tree->surfaceCount )
		++totalChildren;
	if ( smodelIndexCount )
		++totalChildren;

	GfxAabbTree *children = (GfxAabbTree *)Hunk_AllocAlignInternal( totalChildren * sizeof( GfxAabbTree ), 4 );
	tree->childrenOffset = (char *)children - (char *)tree;

	if ( tree->surfaceCount )
	{
		GfxAabbTree *childTree = (GfxAabbTree *)((char *)tree + tree->childrenOffset) + tree->childCount++;
		Vec3Copy( tree->mins, childTree->mins );
		Vec3Copy( tree->maxs, childTree->maxs );
		childTree->startSurfIndex = tree->startSurfIndex;
		childTree->surfaceCount = tree->surfaceCount;
	}

	smodelIndexes = tree->smodelIndexes;
	smodelIndexCount = tree->smodelIndexCount;
	for ( int i = 0; i < 4; ++i )
	{
		int count = childCount[i];
		if ( count )
		{
			GfxAabbTree *childTree = (GfxAabbTree *)((char *)tree + tree->childrenOffset) + tree->childCount++;
			childTree->smodelIndexCount = (unsigned short)count;
			assert( childTree->smodelIndexCount == count );
			childTree->smodelIndexes = smodelIndexes;
			R_SortGfxAabbTree( world, childTree );
			smodelIndexes += count;
			smodelIndexCount -= count;
		}
	}

	if ( smodelIndexCount )
	{
		GfxAabbTree *childTree = (GfxAabbTree *)((char *)tree + tree->childrenOffset) + tree->childCount++;
		childTree->smodelIndexCount = (unsigned short)smodelIndexCount;
		assert( childTree->smodelIndexCount == smodelIndexCount );
		childTree->smodelIndexes = smodelIndexes;
		R_SortGfxAabbTree( world, childTree );
	}
}

/*
=============
R_AddStaticModelToAabbTree_r
=============
*/
static void R_AddStaticModelToAabbTree_r( const GfxWorld *world, GfxAabbTree *tree, int smodelIndex )
{
	if ( (tree->smodelIndexCount & (tree->smodelIndexCount - 1)) == 0 )
	{
		int smodelIndexCount = tree->smodelIndexCount ? 2 * tree->smodelIndexCount : 1;
		unsigned short *smodelIndexes = (unsigned short *)Hunk_AllocateTempMemoryInternal( smodelIndexCount * sizeof( unsigned short ) );
		memcpy( smodelIndexes, tree->smodelIndexes, tree->smodelIndexCount * sizeof( unsigned short ) );
		tree->smodelIndexes = smodelIndexes;
	}
	tree->smodelIndexes[tree->smodelIndexCount] = (unsigned short)smodelIndex;
	++tree->smodelIndexCount;
	if ( !tree->childCount )
		return;

	const GfxStaticModelInst *smodelInst = &world->dpvs.smodelInsts[smodelIndex];
	for ( int childIndex = 0; childIndex < tree->childCount; ++childIndex )
	{
		GfxAabbTree *childTree = (GfxAabbTree *)((char *)tree + tree->childrenOffset) + childIndex;
		if ( childTree->mins[0] > smodelInst->mins[0]
			|| childTree->mins[1] > smodelInst->mins[1]
			|| childTree->mins[2] > smodelInst->mins[2]
			|| childTree->maxs[0] < smodelInst->maxs[0]
			|| childTree->maxs[1] < smodelInst->maxs[1]
			|| childTree->maxs[2] < smodelInst->maxs[2] )
			continue;
		R_AddStaticModelToAabbTree_r( world, childTree, smodelIndex );
		return;
	}

	for ( int childIndex = 0; childIndex < tree->childCount; ++childIndex )
	{
		GfxAabbTree *childTree = (GfxAabbTree *)((char *)tree + tree->childrenOffset) + childIndex;
		if ( !childTree->surfaceCount )
		{
			for ( int axis = 0; axis < 3; ++axis )
			{
				if ( childTree->mins[axis] > smodelInst->mins[axis] )
					childTree->mins[axis] = smodelInst->mins[axis];
				if ( childTree->maxs[axis] < smodelInst->maxs[axis] )
					childTree->maxs[axis] = smodelInst->maxs[axis];
			}
			R_AddStaticModelToAabbTree_r( world, childTree, smodelIndex );
			return;
		}
	}

	GfxAabbTree *newChildren = (GfxAabbTree *)Hunk_AllocAlignInternal( (tree->childCount + 1) * sizeof( GfxAabbTree ), 4 );
	GfxAabbTree *children = (GfxAabbTree *)((char *)tree + tree->childrenOffset);
	memcpy( newChildren, children, tree->childCount * sizeof( GfxAabbTree ) );
	tree->childrenOffset = (char *)newChildren - (char *)tree;
	for ( int i = 0; i < tree->childCount; ++i )
	{
		GfxAabbTree *oldChild = &children[i];
		newChildren[i].childrenOffset = ((char *)oldChild + oldChild->childrenOffset) - (char *)&newChildren[i];
	}
	GfxAabbTree *childTree = (GfxAabbTree *)((char *)tree + tree->childrenOffset) + tree->childCount++;
	Vec3Copy( smodelInst->mins, childTree->mins );
	Vec3Copy( smodelInst->maxs, childTree->maxs );
	R_AddStaticModelToAabbTree_r( world, childTree, smodelIndex );
}

/*
=============
R_AddStaticModelToCell
=============
*/
static void R_AddStaticModelToCell( const GfxWorld *world, const GfxStaticModelInst *smodelInst, int cellIndex )
{
	assert( smodelInst );
	assert( cellIndex >= 0 && cellIndex < world->dpvsPlanes.cellCount );
	GfxCell *cell = &world->cells[cellIndex];
	int smodelIndex = smodelInst - world->dpvs.smodelInsts;
	GfxAabbTree *tree = cell->aabbTree;
	assert( tree );
	if ( !tree->smodelIndexCount || tree->smodelIndexes[tree->smodelIndexCount - 1] != smodelIndex )
		R_AddStaticModelToAabbTree_r( world, cell->aabbTree, smodelIndex );
}

/*
=============
R_FilterStaticModelIntoCells_r
=============
*/
void R_FilterStaticModelIntoCells_r( GfxWorld *world, unsigned short *node, GfxStaticModelInst *smodelInst, const float *mins, const float *maxs )
{
	float mins2[3];
	float maxs2[3];

	Vec3Copy( mins, mins2 );
	Vec3Copy( maxs, maxs2 );

	for ( ;; )
	{
		int cellIndex = *node;
		int planeIndex = cellIndex - world->dpvsPlanes.cellCount - 1;
		if ( planeIndex < 0 )
		{
			if ( cellIndex )
				R_AddStaticModelToCell( world, smodelInst, cellIndex - 1 );
			return;
		}
		const cplane_s *plane = &world->dpvsPlanes.planes[planeIndex];
		int boxSide = BoxOnPlaneSide( mins2, maxs2, plane );
		if ( boxSide == SMODEL_BOXSIDE_BOTH )
		{
			unsigned short *rightNode = &node[node[1]];
			if ( plane->type < 3 )
			{
				float dist = plane->dist;
				float localmins[3];
				float localmaxs[3];
				Vec3Copy( mins2, localmins );
				localmins[plane->type] = dist;
				Vec3Copy( maxs2, localmaxs );
				localmaxs[plane->type] = dist;
				if ( dist < maxs2[plane->type] )
					R_FilterStaticModelIntoCells_r( world, node + 2, smodelInst, localmins, maxs2 );
				Vec3Copy( localmaxs, maxs2 );
			}
			else
			{
				R_FilterStaticModelIntoCells_r( world, node + 2, smodelInst, mins2, maxs2 );
			}
			node = rightNode;
		}
		else
		{
			node += (boxSide - 1) * (node[1] - 2) + 2;
		}
	}
}

/*
=============
R_FindNearestReflectionProbeInCell
=============
*/
static unsigned int R_FindNearestReflectionProbeInCell( const GfxWorld *world, const GfxCell *cell, const float *origin )
{
	assert( world->reflectionProbeCount < 0xff );
	float bestProbeDist = FLT_MAX;
	unsigned char bestProbe = 0;
	assert( cell->reflectionProbeCount > 0 );
	for ( unsigned int cellProbeIndex = 0; cellProbeIndex < cell->reflectionProbeCount; ++cellProbeIndex )
	{
		unsigned char probeIndex = cell->reflectionProbes[cellProbeIndex];
		bcassert( probeIndex, world->reflectionProbeCount );
		const GfxReflectionProbe *probe = &world->reflectionProbes[probeIndex];
		float delta[3];
		Vec3Sub( origin, probe->origin, delta );
		float testProbeDist = Vec3LengthSq( delta );
		if ( testProbeDist < bestProbeDist )
		{
			bestProbeDist = testProbeDist;
			bestProbe = probeIndex;
		}
	}
	return bestProbe;
}

/*
=============
R_FindNearestReflectionProbe
=============
*/
static unsigned int R_FindNearestReflectionProbe( const GfxWorld *world, const float *origin )
{
	assert( world->reflectionProbeCount < 0xff );
	unsigned char bestProbe = 0;
	float bestProbeDist = FLT_MAX;
	for ( unsigned char probeIndex = 1; probeIndex < world->reflectionProbeCount; ++probeIndex )
	{
		const GfxReflectionProbe *probe = &world->reflectionProbes[probeIndex];
		float delta[3];
		Vec3Sub( origin, probe->origin, delta );
		float testProbeDist = Vec3LengthSq( delta );
		if ( testProbeDist < bestProbeDist )
		{
			bestProbeDist = testProbeDist;
			bestProbe = probeIndex;
		}
	}
	return bestProbe;
}

/*
=============
R_CellForPoint
=============
*/
static int R_CellForPoint( const GfxWorld *world, const float *origin )
{
	assert( world );
	const unsigned short *node = world->dpvsPlanes.nodes;
	int cellCount = world->dpvsPlanes.cellCount + 1;
	for ( ;; )
	{
		unsigned int cellIndex = *node;
		int planeIndex = cellIndex - cellCount;
		if ( planeIndex < 0 )
			return cellIndex - 1;
		const cplane_s *plane = &world->dpvsPlanes.planes[planeIndex];
		float d = Vec3Dot( plane->normal, origin ) - plane->dist;
		node += (d <= 0.0f) * (node[1] - 2) + 2;
	}
}

/*
=============
R_CalcReflectionProbeIndex
=============
*/
static unsigned int R_CalcReflectionProbeIndex( const GfxWorld *world, const float *origin )
{
	int cellIndex = R_CellForPoint( world, origin );
	if ( cellIndex == -1 )
		return R_FindNearestReflectionProbe( world, origin );
	bcassert( cellIndex, world->dpvsPlanes.cellCount );
	return R_FindNearestReflectionProbeInCell( world, &world->cells[cellIndex], origin );
}

/*
=============
R_SetStaticModelReflectionProbe
=============
*/
void R_SetStaticModelReflectionProbe( const GfxWorld *world, const GfxStaticModelInst *smodelInst, GfxStaticModelDrawInst *smodelDrawInst )
{
	float center[3];

	Vec3Avg( smodelInst->mins, smodelInst->maxs, center );
	unsigned int reflectionProbeIndex = R_CalcReflectionProbeIndex( world, center );
	smodelDrawInst->reflectionProbeIndex = (unsigned char)reflectionProbeIndex;
	assert( smodelDrawInst->reflectionProbeIndex == reflectionProbeIndex );
}

/*
=============
R_CreateStaticModel
=============
*/
void R_CreateStaticModel( XModel *model, const float *origin, const float (*axis)[3], float scale, GfxStaticModelDrawInst *smodelDrawInst, GfxStaticModelInst *smodelInst, unsigned char flags )
{
	smodelDrawInst->model = model;
	Vec3Copy( origin, smodelDrawInst->placement.origin );
	Vec3PackNormAxis( axis, smodelDrawInst->placement.axis );
	smodelDrawInst->placement.scale = scale;
	R_GetXModelBounds( model, axis, smodelInst->mins, smodelInst->maxs );
	Vec3Mad( origin, scale, smodelInst->mins, smodelInst->mins );
	Vec3Mad( origin, scale, smodelInst->maxs, smodelInst->maxs );
	assert( scale );
	smodelDrawInst->cullDist = XModelGetLodOutDist( model ) * scale;
	smodelDrawInst->reflectionProbeIndex = 0;
	smodelDrawInst->flags = flags;
}

int marker_r_staticmodel_load_obj;
