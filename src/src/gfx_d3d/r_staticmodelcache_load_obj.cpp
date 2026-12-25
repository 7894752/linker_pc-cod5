/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../xanim/xmodel.h"
#include "r_xsurface.h"
#include "../database/db_assettypes.h"
#include <algorithm>

#define SMC_MIN_ALLOC_BITS  4
#define SMC_MAX_ALLOC_BITS  9
#define SMC_MIN_USE_COUNT   16
#define SMC_CACHE_COUNT     4
#define SMC_MAX_STATS       512

struct GfxSModelSurfStats
{
	XModel *model;
	unsigned int lod;
	unsigned int smcAllocBits;
	unsigned int useCount;
};

unsigned int XModelGetLodNumSurfs( const XModel *model, int lod );
int XModelGetSurfaces( const XModel *model, XSurface **surfaces, int lod );
int XModelGetNumLods( const XModel *model );
float XModelGetLodDist( const XModel *model, unsigned int lod );
void XModelSetSModelCacheForLod( XModel *model, unsigned int lod, unsigned int smcIndex, unsigned int smcAllocBits );
float random( void );
void PointInCircleFromUniformDeviates( float radiusDeviate, float yawDeviate, vec2_t point );
float Vec2DistanceSq( const float *point0, const float *point1 );

/*
=============
R_GetSModelCacheAllocBits
=============
*/
static unsigned int R_GetSModelCacheAllocBits( const XModel *model, int lod )
{
	unsigned int surfCount = XModelGetLodNumSurfs( model, lod );
	XSurface *surfs;
	XModelGetSurfaces( model, &surfs, lod );
	int triCount = 0;
	int vertCount = 0;
	for ( unsigned int surfIter = 0; surfIter < surfCount; ++surfIter )
	{
		vertCount += XSurfaceGetNumVerts( &surfs[surfIter] );
		triCount += XSurfaceGetNumTris( &surfs[surfIter] );
	}
	int minPoolSize = I_max( 4 * vertCount, 3 * triCount );
	int minBitsNeeded = 32 - CountLeadingZeros( (minPoolSize + 3) / 4 - 1 );
	return minBitsNeeded <= SMC_MIN_ALLOC_BITS ? SMC_MIN_ALLOC_BITS : minBitsNeeded;
}

/*
=============
R_CompareSModelStats_Score
=============
*/
static bool R_CompareSModelStats_Score( const GfxSModelSurfStats &s0, const GfxSModelSurfStats &s1 )
{
	return (s1.useCount << s0.smcAllocBits) < (s0.useCount << s1.smcAllocBits);
}

/*
=============
R_MaxModelsInDistRange
=============
*/
static unsigned int R_MaxModelsInDistRange( const float *mins, const float *maxs, const GfxStaticModelDrawInst *const *drawInstArray, unsigned int drawInstCount, float distMin, float distMax )
{
	float mid[2];
	float size[2];
	mid[0] = (mins[0] + maxs[0]) * 0.5f;
	mid[1] = (maxs[1] + mins[1]) * 0.5f;
	Vec2Sub( mid, mins, size );

	float distMinSq = distMin * distMin;
	unsigned int maxModelsInRange = 0;
	float distMaxSq = distMax * distMax;
	unsigned int dartCount = I_max( 100, drawInstCount >> 2 );

	for ( unsigned int dartIndex = 0; dartIndex < dartCount; ++dartIndex )
	{
		float testPos[2];
		PointInCircleFromUniformDeviates( random(), random(), testPos );
		testPos[0] = testPos[0] * size[0] + mid[0];
		testPos[1] = testPos[1] * size[1] + mid[1];

		unsigned int modelsInRange = 0;
		unsigned int drawInstCutoff = drawInstCount - maxModelsInRange;
		for ( unsigned int drawInstIter = 0; drawInstIter < drawInstCutoff; ++drawInstIter )
		{
			float distSq = Vec2DistanceSq( testPos, drawInstArray[drawInstIter]->placement.origin );
			if ( distSq > distMinSq && distSq < distMaxSq )
			{
				++modelsInRange;
				if ( drawInstCutoff < drawInstCount )
					++drawInstCutoff;
			}
		}
		if ( maxModelsInRange < modelsInRange )
		{
			maxModelsInRange = modelsInRange;
			if ( modelsInRange == drawInstCount )
				break;
		}
	}
	return maxModelsInRange;
}

/*
=============
R_AddSModelListStats
=============
*/
static unsigned int R_AddSModelListStats( const GfxStaticModelDrawInst *const *drawInstArray, unsigned int drawInstCount, GfxSModelSurfStats *stats, unsigned int statsCount, unsigned int statsLimit )
{
	if ( drawInstCount < SMC_MIN_USE_COUNT )
		return statsCount;

	XModel *model = drawInstArray[0]->model;
	unsigned int lodCount = XModelGetNumLods( model );
	if ( statsCount + lodCount > statsLimit )
		return statsCount;

	float mins[2];
	float maxs[2];
	ClearBounds2D( mins, maxs );
	for ( unsigned int drawInstIter = 0; drawInstIter < drawInstCount; ++drawInstIter )
		AddPointToBounds2D( drawInstArray[drawInstIter]->placement.origin, mins, maxs );

	float prevLodDist = 0.0f;
	for ( unsigned int lodIter = 0; lodIter < lodCount; ++lodIter )
	{
		float lodDist = XModelGetLodDist( model, lodIter );
		unsigned int smcAllocBits = R_GetSModelCacheAllocBits( model, lodIter );
		if ( smcAllocBits <= SMC_MAX_ALLOC_BITS )
		{
			unsigned int useCount = R_MaxModelsInDistRange( mins, maxs, drawInstArray, drawInstCount, prevLodDist, lodDist );
			if ( useCount >= SMC_MIN_USE_COUNT )
			{
				stats[statsCount].model = model;
				stats[statsCount].lod = lodIter;
				stats[statsCount].useCount = useCount;
				stats[statsCount].smcAllocBits = smcAllocBits;
				++statsCount;
			}
		}
		prevLodDist = lodDist;
	}
	return statsCount;
}

/*
=============
R_CompareSModels_Model
=============
*/
static bool R_CompareSModels_Model( const GfxStaticModelDrawInst *s0, const GfxStaticModelDrawInst *s1 )
{
	return s0->model < s1->model;
}

/*
=============
R_OptimalSModelResourceStats
=============
*/
static unsigned int R_OptimalSModelResourceStats( GfxWorld *world, GfxSModelSurfStats *stats, unsigned int statLimit )
{
	assert( world );
	if ( !world->dpvs.smodelCount )
		return 0;

	const GfxStaticModelDrawInst **drawInstArray = (const GfxStaticModelDrawInst **)Hunk_AllocateTempMemoryInternal( world->dpvs.smodelCount * sizeof( const GfxStaticModelDrawInst * ) );
	for ( unsigned int smodelIter = 0; smodelIter != world->dpvs.smodelCount; ++smodelIter )
		drawInstArray[smodelIter] = &world->dpvs.smodelDrawInsts[smodelIter];

	std::sort( drawInstArray, drawInstArray + world->dpvs.smodelCount, R_CompareSModels_Model );

	unsigned int statCount = 0;
	unsigned int smodelIter = 0;
	while ( smodelIter != world->dpvs.smodelCount )
	{
		unsigned int smodelIterNext = smodelIter;
		while ( smodelIterNext != world->dpvs.smodelCount && drawInstArray[smodelIterNext]->model == drawInstArray[smodelIter]->model )
			++smodelIterNext;
		statCount = R_AddSModelListStats( &drawInstArray[smodelIter], smodelIterNext - smodelIter, stats, statCount, statLimit );
		smodelIter = smodelIterNext;
	}
	Hunk_FreeTempMemory( drawInstArray );
	return statCount;
}

/*
=============
R_GetEntryCount
=============
*/
static unsigned int R_GetEntryCount( const GfxSModelSurfStats *stats )
{
	int maxCount = 1 << (16 - stats->smcAllocBits);
	return maxCount < (int)stats->useCount ? maxCount : stats->useCount;
}

/*
=============
R_AssignSModelCacheIndex
=============
*/
static unsigned char R_AssignSModelCacheIndex( unsigned int smcAllocBits, unsigned int maxEntryCount, unsigned int *smcUseCount )
{
	unsigned int usedCount = maxEntryCount << smcAllocBits;
	unsigned int leastUsedCache = 0;
	for ( unsigned int cacheIter = 1; cacheIter < SMC_CACHE_COUNT; ++cacheIter )
	{
		if ( smcUseCount[cacheIter] < smcUseCount[leastUsedCache] )
			leastUsedCache = cacheIter;
	}
	smcUseCount[leastUsedCache] += usedCount;
	return (unsigned char)leastUsedCache;
}

/*
=============
R_InitStaticModelCache
=============
*/
void R_InitStaticModelCache( GfxWorld *world )
{
	GfxSModelSurfStats stats[SMC_MAX_STATS];
	unsigned int smcUseCount[SMC_CACHE_COUNT];

	assert( world );
	memset( smcUseCount, 0, sizeof( smcUseCount ) );
	unsigned int statCount = R_OptimalSModelResourceStats( world, stats, SMC_MAX_STATS );
	std::sort( stats, stats + statCount, R_CompareSModelStats_Score );

	for ( unsigned int statIter = 0; statIter < statCount; ++statIter )
	{
		XModel *model = stats[statIter].model;
		unsigned int lod = stats[statIter].lod;
		unsigned int entryCount = R_GetEntryCount( &stats[statIter] );
		unsigned char smcIndex = R_AssignSModelCacheIndex( stats[statIter].smcAllocBits, entryCount, smcUseCount );
		XModelSetSModelCacheForLod( model, lod, smcIndex, stats[statIter].smcAllocBits );
	}
}

int marker_r_staticmodelcache_load_obj;

/*
=============
R_PopulateStaticModelCacheLods
=============
*/
// Dead-code reconstruction (not original source)
unsigned int R_PopulateStaticModelCacheLods( GfxWorld *world, unsigned int statLimit, unsigned int *smcUseCount )
{
	GfxSModelSurfStats *stats = (GfxSModelSurfStats *)Hunk_AllocateTempMemoryInternal( statLimit * sizeof( GfxSModelSurfStats ) );
	unsigned int statCount = R_OptimalSModelResourceStats( world, stats, statLimit );
	for ( unsigned int i = 0; i < statCount; ++i )
	{
		unsigned int entryCount = R_GetEntryCount( &stats[i] );
		unsigned char smcIndex = R_AssignSModelCacheIndex( stats[i].smcAllocBits, entryCount, smcUseCount );
		XModelSetSModelCacheForLod( stats[i].model, stats[i].lod, smcIndex, stats[i].smcAllocBits );
	}
	Hunk_FreeTempMemory( stats );
	return statCount;
}
