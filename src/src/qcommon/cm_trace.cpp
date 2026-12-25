/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <float.h>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../database/db_assettypes.h"
#include "qfiles.h"
#include "cm_local.h"

#define CAPSULE_MODEL_HANDLE 0x3FFF
#define TEMP_BRUSH_MODEL_HANDLE 0x4000
#define SURFACE_CLIP_EPSILON 0.125f
#define TRACE_EPSILON (4.0f * FLT_EPSILON)

/*
=============
CM_IsTraceDeltaNegligible
=============
*/
// Dead-code reconstruction (not original source)
bool CM_IsTraceDeltaNegligible( float delta )
{
	return I_fabs( delta ) < TRACE_EPSILON;
}

#define MIN_WALK_NORMAL 0.7f
#define THREAD_VALUE_TRACE 3
#define MAX_LEAF_LIST 1024
#define UNDEFINED_LOCAL_BONE 254

typedef unsigned int clipHandle_t;

int marker_cm_trace;

void *Sys_GetValue( int valueIndex );
void CM_GetTraceThreadInfo( TraceThreadInfo *threadInfo );
void CM_CalcTraceExtents( TraceExtents *extents );
int CM_TraceBox( const TraceExtents *extents, const float mins[3], const float maxs[3], float fraction );

/*
=============
CM_GetBox
=============
*/
static inline void CM_GetBox( cbrush_t **box_brush, cmodel_t **box_model )
{
	TraceThreadInfo *value;

	value = (TraceThreadInfo *)Sys_GetValue( THREAD_VALUE_TRACE );
	*box_brush = value->box_brush;
	*box_model = value->box_model;
}

/*
=============
CM_ClipHandleToModel
=============
*/
static inline cmodel_t *CM_ClipHandleToModel( clipHandle_t handle )
{
	cbrush_t *box_brush;
	cmodel_t *box_model;

	if ( handle < cm.numSubModels )
		return &cm.cmodels[handle];
	CM_GetBox( &box_brush, &box_model );
	return box_model;
}

/*
=============
CM_PositionTestInBrush
=============
*/
static void CM_PositionTestInBrush( const traceWork_t *tw, const cbrush_t *brush, trace_t *trace )
{
	int i;
	cbrushside_t *side;
	cplane_t *plane;
	float dist;
	float d1;
	float offsetDotNormal;

	const float *mins = brush->mins;
	const float *maxs = brush->maxs;

	if ( tw->bounds[0][0] >= maxs[0]
	  || tw->bounds[0][1] >= maxs[1]
	  || tw->bounds[0][2] >= maxs[2]
	  || tw->bounds[1][0] <= mins[0]
	  || tw->bounds[1][1] <= mins[1]
	  || tw->bounds[1][2] <= mins[2] )
	{
		return;
	}

	side = brush->sides;
	i = brush->numsides;
	for ( ; i; --i, ++side )
	{
		plane = side->plane;
		offsetDotNormal = I_fabs( tw->offsetZ * plane->normal[2] );
		dist = plane->dist + tw->radius + offsetDotNormal;
		d1 = Vec3Dot( tw->extents.start, plane->normal ) - dist;
		if ( d1 > 0.0f )
			return;
	}

	trace->fraction = 0.0f;
	trace->startsolid = true;
	trace->allsolid = true;
	trace->contents = brush->contents;
	trace->surfaceFlags = 0;
}

/*
=============
CM_TestInLeafBrushNode_r
=============
*/
static void CM_TestInLeafBrushNode_r( const traceWork_t *tw, cLeafBrushNode_s *node, trace_t *trace )
{
	int k;
	volatile unsigned short *brushes;
	cbrush_t *b;

	while ( (node->contents & tw->contents) != 0 )
	{
		if ( node->leafBrushCount )
		{
			if ( node->leafBrushCount > 0 )
			{
				brushes = node->data.leaf.brushes;
				for ( k = 0; k < node->leafBrushCount; ++k )
				{
					b = &cm.brushes[brushes[k]];
					if ( b->contents & tw->contents )
					{
						CM_PositionTestInBrush( tw, b, trace );
						if ( trace->allsolid )
							return;
					}
				}
				return;
			}
			CM_TestInLeafBrushNode_r( tw, node + 1, trace );
			if ( trace->allsolid )
				return;
		}

		if ( tw->bounds[0][(int)node->axis] > node->data.children.dist )
		{
			node += node->data.children.childOffset[0];
		}
		else
		{
			if ( tw->bounds[1][(int)node->axis] >= node->data.children.dist )
			{
				CM_TestInLeafBrushNode_r( tw, node + node->data.children.childOffset[0], trace );
				if ( trace->allsolid )
					return;
			}
			node += node->data.children.childOffset[1];
		}
	}
}

/*
=============
CM_TestInLeafBrushNode
=============
*/
static int CM_TestInLeafBrushNode( traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int i;

	for ( i = 0; i < 3; ++i )
	{
		if ( tw->bounds[1][i] <= leaf->mins[i] || tw->bounds[0][i] >= leaf->maxs[i] )
			return 0;
	}
	CM_TestInLeafBrushNode_r( tw, &cm.leafbrushNodes[leaf->leafBrushNode], trace );
	return trace->allsolid;
}

/*
=============
CM_TestInLeaf
=============
*/
static inline void CM_TestInLeaf( traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	if ( (leaf->brushContents & tw->contents) != 0 && CM_TestInLeafBrushNode( tw, leaf, trace ) )
		return;
	if ( (leaf->terrainContents & tw->contents) != 0 )
		CM_MeshTestInLeaf( tw, leaf, trace );
}

/*
=============
CM_TestCapsuleInCapsule
=============
*/
static void CM_TestCapsuleInCapsule( const traceWork_t *tw, trace_t *trace )
{
	int i;
	vec3_t top;
	vec3_t bottom;
	vec3_t p1;
	vec3_t p2;
	vec3_t tmp;
	vec3_t offset;
	vec3_t symetricSize[2];
	float radius;
	float halfwidth;
	float halfheight;
	float offs;
	float r;
	float fTotalHalfHeight;
	float fHeightDiff;

	Vec3Copy( tw->extents.start, top );
	top[2] += tw->offsetZ;
	Vec3Copy( tw->extents.start, bottom );
	bottom[2] -= tw->offsetZ;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (tw->threadInfo.box_model->maxs[i] + tw->threadInfo.box_model->mins[i]) * 0.5f;
		symetricSize[1][i] = tw->threadInfo.box_model->maxs[i] - offset[i];
	}
	halfwidth = symetricSize[1][0];
	halfheight = symetricSize[1][2];
	radius = (halfwidth > halfheight) ? halfheight : halfwidth;
	offs = halfheight - radius;

	r = (radius + tw->radius) * (radius + tw->radius);

	Vec3Copy( offset, p1 );
	p1[2] += offs;
	Vec3Sub( p1, top, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}
	Vec3Sub( p1, bottom, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}

	Vec3Copy( offset, p2 );
	p2[2] -= offs;
	Vec3Sub( p2, top, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}
	Vec3Sub( p2, bottom, tmp );
	if ( Vec3LengthSq( tmp ) < r )
	{
		trace->fraction = 0.0f;
		trace->startsolid = true;
		trace->allsolid = true;
		trace->surfaceFlags = 0;
		return;
	}

	fHeightDiff = tw->extents.start[2] - offset[2];
	fTotalHalfHeight = tw->size[2] + offs - tw->radius;
	if ( I_fabs( fHeightDiff ) <= fTotalHalfHeight )
	{
		top[2] = 0.0f;
		offset[2] = 0.0f;
		Vec3Sub( top, offset, tmp );
		if ( Vec3LengthSq( tmp ) < r )
		{
			trace->fraction = 0.0f;
			trace->startsolid = true;
			trace->allsolid = true;
			trace->surfaceFlags = 0;
		}
	}
}

/*
=============
CM_PositionTest
=============
*/
static void CM_PositionTest( traceWork_t *tw, trace_t *trace, const col_prim_t *prims, int nprims )
{
	leafList_s ll;
	unsigned short leafs[MAX_LEAF_LIST];
	int i;

	if ( nprims )
	{
		for ( i = 0; i < nprims; ++i )
		{
			if ( trace->allsolid )
				break;
			if ( !prims[i].type )
			{
				CM_MeshTestGeomInLeaf( tw, prims[i].tree, trace );
			}
			else
			{
				const cbrush_t *brush = prims[i].brush;
				if ( brush->contents & tw->contents )
					CM_PositionTestInBrush( tw, brush, trace );
			}
		}
		return;
	}

	if ( trace->allsolid )
		return;

	Vec3Sub( tw->extents.start, tw->size, ll.bounds[0] );
	ll.bounds[1][0] = tw->extents.start[0] + tw->size[0];
	ll.bounds[1][1] = tw->extents.start[1] + tw->size[1];
	ll.bounds[1][2] = tw->extents.start[2] + tw->size[2];
	for ( i = 0; i < 3; ++i )
	{
		ll.bounds[0][i] -= 1.0f;
		ll.bounds[1][i] += 1.0f;
	}
	ll.count = 0;
	ll.maxcount = MAX_LEAF_LIST;
	ll.list = leafs;
	ll.lastLeaf = 0;
	ll.overflowed = 0;

	CM_BoxLeafnums_r( &ll, 0 );
	if ( !ll.count )
		return;

	for ( i = 0; i < ll.count; ++i )
	{
		if ( trace->allsolid )
			break;
		CM_TestInLeaf( tw, &cm.leafs[leafs[i]], trace );
	}
}

/*
=============
CM_TraceThroughBrush
=============
*/
static void CM_TraceThroughBrush( const traceWork_t *tw, const cbrush_t *brush, trace_t *trace )
{
	int i;
	int j;
	const cbrushside_t *side;
	const cplane_t *plane;
	float dist;
	float enterFrac;
	float leaveFrac;
	float sign;
	const cbrushside_t *leadside;
	float d1;
	float d2;
	bool allsolid;
	float f;
	float frac;
	float delta;
	float offsetDotNormal;
	cbrushside_t axialSide;
	cplane_t axialPlane;
	const float *bounds;
	int index;

	allsolid = true;
	enterFrac = 0.0f;
	leaveFrac = trace->fraction;
	sign = -1.0f;
	leadside = NULL;

	bounds = brush->mins;
	index = 0;
	for ( ;; )
	{
		for ( j = 0; j < 3; ++j )
		{
			d1 = (tw->extents.start[j] - bounds[j]) * sign - tw->radiusOffset[j];
			d2 = (tw->extents.end[j] - bounds[j]) * sign - tw->radiusOffset[j];
			if ( d1 > 0.0f )
			{
				if ( d2 >= I_fmin( d1, SURFACE_CLIP_EPSILON ) )
					return;
				frac = (d1 - SURFACE_CLIP_EPSILON) * tw->extents.invDelta[j] * sign;
				if ( frac >= leaveFrac )
					return;
				if ( d2 > 0.0f )
					allsolid = false;
				if ( frac > enterFrac )
				{
					enterFrac = frac;
				}
				else if ( leadside )
				{
					continue;
				}
				axialPlane.normal[0] = 0.0f;
				axialPlane.normal[1] = 0.0f;
				axialPlane.normal[2] = 0.0f;
				axialSide.materialNum = brush->axialMaterialNum[index][j];
				axialPlane.normal[j] = sign;
				axialSide.plane = &axialPlane;
				leadside = &axialSide;
			}
			else if ( d2 > 0.0f )
			{
				frac = d1 * tw->extents.invDelta[j] * sign;
				if ( frac <= enterFrac )
					return;
				allsolid = false;
				leaveFrac = I_fmin( leaveFrac, frac );
			}
		}
		if ( index )
			break;
		sign = 1.0f;
		bounds = brush->maxs;
		index = 1;
	}

	i = brush->numsides;
	if ( i )
	{
		side = brush->sides;
		for ( ; i; --i, ++side )
		{
			plane = side->plane;
			offsetDotNormal = I_fabs( tw->offsetZ * plane->normal[2] );
			dist = plane->dist + tw->radius + offsetDotNormal;

			d1 = Vec3Dot( tw->extents.start, plane->normal ) - dist;
			d2 = Vec3Dot( tw->extents.end, plane->normal ) - dist;

			if ( d1 > 0.0f )
			{
				if ( d2 >= I_fmin( d1, SURFACE_CLIP_EPSILON ) )
					return;
				if ( d2 > 0.0f )
					allsolid = false;
				delta = d1 - d2;
				f = d1 - SURFACE_CLIP_EPSILON;
				if ( f > enterFrac * delta )
				{
					enterFrac = f / delta;
					if ( enterFrac >= leaveFrac )
						return;
				}
				else if ( leadside )
				{
					continue;
				}
				leadside = side;
			}
			else if ( d2 > 0.0f )
			{
				delta = d1 - d2;
				if ( d1 > leaveFrac * delta )
				{
					leaveFrac = d1 / delta;
					if ( enterFrac >= leaveFrac )
						return;
				}
				allsolid = false;
			}
		}
	}

	trace->contents = brush->contents;
	if ( !leadside )
	{
		trace->startsolid = true;
		if ( allsolid )
		{
			trace->fraction = 0.0f;
			trace->allsolid = true;
			trace->surfaceFlags = 0;
		}
		return;
	}

	trace->fraction = enterFrac;
	Vec3Copy( leadside->plane->normal, trace->normal );
	dmaterial_t *mat = &cm.materials[leadside->materialNum];
	trace->surfaceFlags = mat->surfaceFlags;
	trace->material = mat->material;
	trace->walkable = false;
}

/*
=============
CM_TraceThroughLeafBrushNode_r
=============
*/
static void CM_TraceThroughLeafBrushNode_r( const traceWork_t *tw, cLeafBrushNode_s *node, const float *p1_, const float *p2, trace_t *trace )
{
	int side;
	float p1[4];
	float mid[4];
	int k;
	volatile unsigned short *brushes;
	cbrush_t *b;
	float t1;
	float t2;
	float offset;
	float tmax;
	float tmin;
	float diff;
	float absDiff;
	float t;
	float invDist;
	float frac;
	float frac2;

	Vec4Copy( p1_, p1 );

	while ( (node->contents & tw->contents) != 0 )
	{
		if ( node->leafBrushCount )
		{
			if ( node->leafBrushCount > 0 )
			{
				brushes = node->data.leaf.brushes;
				for ( k = 0; k < node->leafBrushCount; ++k )
				{
					b = &cm.brushes[brushes[k]];
					if ( b->contents & tw->contents )
						CM_TraceThroughBrush( tw, b, trace );
				}
				return;
			}
			CM_TraceThroughLeafBrushNode_r( tw, node + 1, p1, p2, trace );
		}

		t1 = p1[node->axis] - node->data.children.dist;
		t2 = p2[node->axis] - node->data.children.dist;
		offset = tw->size[(int)node->axis] + SURFACE_CLIP_EPSILON - node->data.children.range;
		tmax = I_fmax( t1, t2 );
		tmin = I_fmin( t1, t2 );

		if ( tmin >= offset )
		{
			if ( tmax <= -offset )
				return;
			node += node->data.children.childOffset[0];
			continue;
		}
		if ( tmax <= -offset )
		{
			node += node->data.children.childOffset[1];
			continue;
		}
		if ( trace->fraction <= p1[3] )
			return;

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}

		frac = I_fmin( frac, 1.0f );
		Vec4Lerp( p1, p2, frac, mid );
		CM_TraceThroughLeafBrushNode_r( tw, node + node->data.children.childOffset[side], p1, mid, trace );
		frac2 = I_fmax( frac2, 0.0f );
		Vec4Lerp( p1, p2, frac2, p1 );
		node += node->data.children.childOffset[1 - side];
	}
}

/*
=============
CM_TraceThroughLeafBrushNode
=============
*/
static bool CM_TraceThroughLeafBrushNode( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	vec3_t absmin;
	vec3_t absmax;
	float start[4];
	float end[4];

	Vec3Sub( leaf->mins, tw->size, absmin );
	Vec3Add( leaf->maxs, tw->size, absmax );
	if ( CM_TraceBox( &tw->extents, absmin, absmax, trace->fraction ) )
		return false;

	Vec3Copy( tw->extents.start, start );
	Vec3Copy( tw->extents.end, end );
	start[3] = 0.0f;
	end[3] = trace->fraction;

	CM_TraceThroughLeafBrushNode_r( tw, &cm.leafbrushNodes[leaf->leafBrushNode], start, end, trace );
	if ( trace->fraction == 0.0f )
		return true;
	return false;
}

/*
=============
CM_TraceThroughLeaf
=============
*/
static void CM_TraceThroughLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int k;
	const CollisionAabbTree *aabbTree;

	if ( trace->fraction == 0.0f )
		return;
	if ( (leaf->brushContents & tw->contents) != 0 && CM_TraceThroughLeafBrushNode( tw, leaf, trace ) )
		return;
	if ( (leaf->terrainContents & tw->contents) != 0 )
	{
		for ( k = 0; k < leaf->collAabbCount; ++k )
		{
			aabbTree = &cm.aabbTrees[leaf->firstCollAabbIndex + k];
			_mm_prefetch( (const char *)aabbTree, _MM_HINT_T0 );
			if ( trace->fraction == 0.0f )
				break;
			CM_TraceThroughAabbTree( tw, aabbTree, trace );
		}
	}
}

/*
=============
CM_TestInTempBrush
=============
*/
static void CM_TestInTempBrush( const traceWork_t *tw, trace_t *trace )
{
	PhysGeomList *geoms;
	unsigned int i;
	PhysGeomInfo *info;

	geoms = *tw->threadInfo.geoms;
	for ( i = 0; i < geoms->count; ++i )
	{
		info = &geoms->geoms[i];
		CM_PositionTestInBrush( tw, (const cbrush_t *)info->brush, trace );
		if ( trace->allsolid )
			break;
	}
}

/*
=============
CM_TraceThroughTempBrush
=============
*/
static void CM_TraceThroughTempBrush( const traceWork_t *tw, trace_t *trace )
{
	PhysGeomList *geoms;
	unsigned int i;
	PhysGeomInfo *info;

	if ( trace->fraction == 0.0f )
		return;
	geoms = *tw->threadInfo.geoms;
	for ( i = 0; i < geoms->count; ++i )
	{
		info = &geoms->geoms[i];
		CM_TraceThroughBrush( tw, (const cbrush_t *)info->brush, trace );
		if ( trace->fraction == 0.0f )
			break;
	}
}

/*
=============
CM_TraceSphereThroughSphere
=============
*/
static int CM_TraceSphereThroughSphere( const traceWork_t *tw, const float *vStart, const float *vEnd, const float *vStationary, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEntry;

	Vec3Sub( vStart, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec3LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
	{
		trace->startsolid = true;
		trace->fraction = 0.0f;
		trace->walkable = false;
		Vec3NormalizeTo( vDelta, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->surfaceFlags = 0;

		Vec3Sub( vEnd, vStationary, vDelta );
		if ( Vec3LengthSq( vDelta ) <= fRadiusSqrd )
			trace->allsolid = true;
		return 0;
	}

	fB = Vec3Dot( tw->delta, vDelta );
	if ( fB >= 0.0f )
		return 1;

	fA = tw->deltaLenSq;
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + (fDeltaLen * SURFACE_CLIP_EPSILON) / fB;
	if ( fEntry < trace->fraction )
	{
		trace->fraction = I_fmax( fEntry, 0.0f );
		Vec3Copy( vNormal, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->walkable = false;
		trace->surfaceFlags = 0;
		return 0;
	}
	return 1;
}

/*
=============
CM_TraceDidStartSolid
=============
*/
// Dead-code reconstruction (not original source)
bool CM_TraceDidStartSolid( const trace_t *trace )
{
	if ( !trace )
		return false;
	return trace->startsolid || trace->allsolid;
}

/*
=============
CM_TraceCylinderThroughCylinder
=============
*/
static int CM_TraceCylinderThroughCylinder( const traceWork_t *tw, const float *vStationary, float fStationaryHalfHeight, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEpsilon;
	float fEntry;
	float fTotalHeight;
	float fHitHeight;

	Vec3Sub( tw->extents.start, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec2LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
	{
		fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
		if ( I_fabs( vDelta[2] ) > fTotalHeight )
			return 1;

		trace->fraction = 0.0f;
		vDelta[2] = 0.0f;
		trace->startsolid = true;
		trace->walkable = false;
		Vec3NormalizeTo( vDelta, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->surfaceFlags = 0;

		if ( I_fabs( tw->extents.end[2] - vStationary[2] ) <= fTotalHeight )
			trace->allsolid = true;
		return 0;
	}

	fB = Vec2Dot( tw->delta, vDelta );
	if ( fB >= 0.0f )
		return 1;

	fA = Vec2LengthSq( tw->delta );
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	vDelta[2] = 0.0f;
	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEpsilon = (fDeltaLen * SURFACE_CLIP_EPSILON) / fB;
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + fEpsilon;
	if ( fEntry < trace->fraction )
	{
		fHitHeight = (fEntry - fEpsilon) * tw->delta[2] + tw->extents.start[2] - vStationary[2];
		fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
		if ( I_fabs( fHitHeight ) > fTotalHeight )
			return 1;

		trace->fraction = I_fmax( fEntry, 0.0f );
		Vec3Copy( vNormal, trace->normal );
		trace->contents = tw->threadInfo.box_brush->contents;
		trace->surfaceFlags = 0;
		trace->walkable = false;
		return 0;
	}
	return 1;
}

/*
=============
CM_TraceCapsuleThroughCapsule
=============
*/
static void CM_TraceCapsuleThroughCapsule( const traceWork_t *tw, trace_t *trace )
{
	int i;
	vec3_t starttop;
	vec3_t startbottom;
	vec3_t endtop;
	vec3_t endbottom;
	vec3_t offset;
	vec3_t symetricSize[2];
	float halfwidth;
	float halfheight;
	float radius;
	float offs;
	vec3_t top;
	vec3_t bottom;

	if ( tw->bounds[0][0] > tw->threadInfo.box_model->maxs[0] + 1.0f
	  || tw->bounds[0][1] > tw->threadInfo.box_model->maxs[1] + 1.0f
	  || tw->bounds[0][2] > tw->threadInfo.box_model->maxs[2] + 1.0f
	  || tw->bounds[1][0] < tw->threadInfo.box_model->mins[0] - 1.0f
	  || tw->bounds[1][1] < tw->threadInfo.box_model->mins[1] - 1.0f
	  || tw->bounds[1][2] < tw->threadInfo.box_model->mins[2] - 1.0f )
	{
		return;
	}

	Vec3Copy( tw->extents.start, starttop );
	starttop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.start, startbottom );
	startbottom[2] -= tw->offsetZ;
	Vec3Copy( tw->extents.end, endtop );
	endtop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.end, endbottom );
	endbottom[2] -= tw->offsetZ;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (tw->threadInfo.box_model->mins[i] + tw->threadInfo.box_model->maxs[i]) * 0.5f;
		symetricSize[0][i] = tw->threadInfo.box_model->mins[i] - offset[i];
		symetricSize[1][i] = tw->threadInfo.box_model->maxs[i] - offset[i];
	}
	halfwidth = symetricSize[1][0];
	halfheight = symetricSize[1][2];
	radius = (halfwidth > halfheight) ? halfheight : halfwidth;
	offs = halfheight - radius;

	Vec3Copy( offset, top );
	top[2] += offs;
	Vec3Copy( offset, bottom );
	bottom[2] -= offs;

	if ( startbottom[2] > top[2] )
	{
		if ( !CM_TraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace ) )
			return;
		if ( tw->delta[2] >= 0.0f )
			return;
	}
	else if ( starttop[2] < bottom[2] )
	{
		if ( !CM_TraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace ) )
			return;
		if ( tw->delta[2] <= 0.0f )
			return;
	}

	if ( CM_TraceCylinderThroughCylinder( tw, offset, offs, radius, trace ) )
	{
		if ( endbottom[2] > top[2] )
		{
			if ( startbottom[2] <= top[2] )
				CM_TraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace );
		}
		else if ( endtop[2] < bottom[2] )
		{
			if ( starttop[2] >= bottom[2] )
				CM_TraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace );
		}
	}
}

/*
=============
CM_TraceThroughTree
=============
*/
static void CM_TraceThroughTree( const traceWork_t *tw, int num, const float *p1_, const float *p2, trace_t *trace )
{
	cNode_t *node;
	cplane_t *plane;
	float t1;
	float t2;
	float offset;
	float frac;
	float frac2;
	float invDist;
	float mid[4];
	int side;
	float p1[4];
	float diff;
	float absDiff;
	float t;

	Vec3Copy( p1_, p1 );
	p1[3] = p1_[3];

	while ( num >= 0 )
	{
		node = &cm.nodes[num];
		plane = node->plane;
		if ( plane->type < 3 )
		{
			t1 = p1[plane->type] - plane->dist;
			t2 = p2[plane->type] - plane->dist;
			offset = tw->size[(int)plane->type] + SURFACE_CLIP_EPSILON;
		}
		else
		{
			t1 = Vec3Dot( p1, plane->normal ) - plane->dist;
			t2 = Vec3Dot( p2, plane->normal ) - plane->dist;
			if ( tw->isPoint )
				offset = SURFACE_CLIP_EPSILON;
			else
				offset = tw->boundingRadius + SURFACE_CLIP_EPSILON;
		}

		if ( I_fmin( t1, t2 ) >= offset )
		{
			num = node->children[0];
			continue;
		}
		if ( I_fmax( t1, t2 ) <= -offset )
		{
			num = node->children[1];
			continue;
		}
		if ( trace->fraction <= p1[3] )
			return;

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}

		frac = I_fmin( frac, 1.0f );
		Vec4Lerp( p1, p2, frac, mid );
		CM_TraceThroughTree( tw, node->children[side], p1, mid, trace );
		frac2 = I_fmax( frac2, 0.0f );
		Vec4Lerp( p1, p2, frac2, p1 );
		num = node->children[side ^ 1];
	}

	CM_TraceThroughLeaf( tw, &cm.leafs[-1 - num], trace );
}

/*
=============
CM_CullBox
=============
*/
static __forceinline bool CM_CullBox( const traceWork_t *tw, const hybrid_vector origin, const hybrid_vector halfSize )
{
	vec3_t dist;
	vec3_t boxHalfSize;
	float d, r;

	Vec3Sub( tw->midpoint, origin, dist );
	Vec3Add( halfSize, tw->size, boxHalfSize );

	const float *halfDeltaAbs = tw->halfDeltaAbs;
	d = I_fabs( dist[0] );
	r = halfDeltaAbs[0] + boxHalfSize[0];
	if ( d > r )
		return true;
	d = I_fabs( dist[1] );
	r = halfDeltaAbs[1] + boxHalfSize[1];
	if ( d > r )
		return true;
	d = I_fabs( dist[2] );
	r = boxHalfSize[2] + halfDeltaAbs[2];
	if ( d > r )
		return true;

	if ( tw->axialCullOnly )
		return false;

	const float *halfDelta = tw->halfDelta;
	d = I_fabs( halfDelta[1] * dist[2] - halfDelta[2] * dist[1] );
	r = halfDeltaAbs[1] * boxHalfSize[2] + boxHalfSize[1] * halfDeltaAbs[2];
	if ( d > r )
		return true;
	d = I_fabs( halfDelta[2] * dist[0] - halfDelta[0] * dist[2] );
	r = halfDeltaAbs[0] * boxHalfSize[2] + boxHalfSize[0] * halfDeltaAbs[2];
	if ( d > r )
		return true;
	d = I_fabs( halfDelta[0] * dist[1] - halfDelta[1] * dist[0] );
	r = tw->halfDeltaAbs[1] * boxHalfSize[0] + tw->halfDeltaAbs[0] * boxHalfSize[1];
	if ( d > r )
		return true;

	return false;
}

/*
=============
CM_TraceThroughPrimitives
=============
*/
static void CM_TraceThroughPrimitives( const traceWork_t *tw, trace_t *trace, const col_prim_t *prims, int nprims )
{
	int i;
	const col_prim_t *prim;
	const CollisionAabbTree *tree;
	dmaterial_t *materialInfo;
	float oldFraction;

	if ( trace->fraction == 0.0f )
		return;

	for ( i = 0; i < nprims; ++i )
	{
		if ( trace->allsolid )
			break;
		prim = &prims[i];
		if ( !prim->type )
		{
			tree = prim->tree;
			materialInfo = &cm.materials[tree->materialIndex];
			if ( tw->contents & materialInfo->contentFlags )
			{
				if ( !CM_CullBox( tw, tree->origin, tree->halfSize ) )
				{
					oldFraction = trace->fraction;
					CM_TraceThroughPartition( tw, tree->u.partitionIndex, trace );
					if ( trace->fraction < oldFraction )
					{
						trace->surfaceFlags = materialInfo->surfaceFlags;
						trace->contents = materialInfo->contentFlags;
						trace->material = materialInfo->material;
					}
				}
			}
		}
		else
		{
			const cbrush_t *brush = prim->brush;
			if ( tw->contents & brush->contents )
				CM_TraceThroughBrush( tw, brush, trace );
		}
		if ( trace->fraction == 0.0f )
			break;
	}
}

/*
=============
CM_SetAxialCullOnly
=============
*/
static void CM_SetAxialCullOnly( traceWork_t *tw )
{
	vec3_t totalExtents;
	float totalVolume;
	float boxOctantVolume;
	float twiceSweptVolume;

	Vec3Sub( tw->bounds[1], tw->bounds[0], totalExtents );
	boxOctantVolume = tw->size[0] * tw->size[1] * tw->size[2];
	twiceSweptVolume = boxOctantVolume * 16.0f * tw->deltaLen;
	totalVolume = totalExtents[0] * totalExtents[1] * totalExtents[2];
	tw->axialCullOnly = twiceSweptVolume > totalVolume;
}

/*
=============
CM_SightTraceThroughBrush
=============
*/
int CM_SightTraceThroughBrush( const traceWork_t *tw, const cbrush_t *brush, int brushNum, trace_t *trace )
{
	int i;
	int j;
	const cbrushside_t *side;
	const cplane_t *plane;
	float dist;
	float enterFrac;
	float leaveFrac;
	float sign;
	float d1;
	float d2;
	float frac;
	float delta;
	float offsetDotNormal;
	const float *bounds;
	int index;

	enterFrac = 0.0f;
	leaveFrac = 1.0f;
	sign = -1.0f;
	bounds = brush->mins;
	index = 0;
	for ( ;; )
	{
		for ( j = 0; j < 3; ++j )
		{
			d1 = (tw->extents.start[j] - bounds[j]) * sign - tw->radiusOffset[j];
			d2 = (tw->extents.end[j] - bounds[j]) * sign - tw->radiusOffset[j];
			if ( d1 > 0.0f )
			{
				if ( d2 > 0.0f )
					return 0;
				frac = d1 * tw->extents.invDelta[j] * sign;
				if ( frac >= leaveFrac )
					return 0;
				enterFrac = I_fmax( enterFrac, frac );
			}
			else if ( d2 > 0.0f )
			{
				frac = d1 * tw->extents.invDelta[j] * sign;
				if ( frac <= enterFrac )
					return 0;
				leaveFrac = I_fmin( leaveFrac, frac );
			}
		}
		if ( index )
			break;
		sign = 1.0f;
		bounds = brush->maxs;
		index = 1;
	}

	i = brush->numsides;
	if ( i )
	{
		side = brush->sides;
		do
		{
			plane = side->plane;
			offsetDotNormal = I_fabs( plane->normal[2] * tw->offsetZ );
			dist = plane->dist + tw->radius + offsetDotNormal;

			d1 = Vec3Dot( tw->extents.start, plane->normal ) - dist;
			d2 = Vec3Dot( tw->extents.end, plane->normal ) - dist;

			if ( d1 > 0.0f )
			{
				delta = d1 - d2;
				if ( d2 > 0.0f )
					return 0;
				if ( d1 > enterFrac * delta )
				{
					enterFrac = d1 / delta;
					if ( enterFrac >= leaveFrac )
						return 0;
				}
			}
			else if ( d2 > 0.0f )
			{
				delta = d1 - d2;
				if ( d1 > leaveFrac * delta )
				{
					leaveFrac = d1 / delta;
					if ( enterFrac >= leaveFrac )
						return 0;
				}
			}
			--i;
			++side;
		} while ( i );
	}

	trace->contents = brush->contents;
	trace->fraction = enterFrac;
	trace->surfaceFlags = 0;
	return brushNum + 1;
}

/*
=============
CM_SightTraceThroughLeafBrushNode_r
=============
*/
static int CM_SightTraceThroughLeafBrushNode_r( const traceWork_t *tw, cLeafBrushNode_s *node, const float *p1_, const float *p2, trace_t *trace )
{
	int side;
	vec3_t p1;
	vec3_t mid;
	int k;
	unsigned short *brushes;
	int brushnum;
	int hitNum;
	float t1;
	float t2;
	float offset;
	float tmax;
	float tmin;
	float diff;
	float absDiff;
	float t;
	float invDist;
	float frac;
	float frac2;

	Vec3Copy( p1_, p1 );

	while ( (node->contents & tw->contents) != 0 )
	{
		if ( node->leafBrushCount )
		{
			if ( node->leafBrushCount > 0 )
			{
				brushes = node->data.leaf.brushes;
				for ( k = 0; k < node->leafBrushCount; ++k )
				{
					brushnum = brushes[k];
					cbrush_t *b = &cm.brushes[brushnum];
					if ( b->contents & tw->contents )
					{
						hitNum = CM_SightTraceThroughBrush( tw, b, brushnum, trace );
						if ( hitNum )
							return hitNum;
					}
				}
				return 0;
			}
			hitNum = CM_SightTraceThroughLeafBrushNode_r( tw, node + 1, p1, p2, trace );
			if ( hitNum )
				return hitNum;
		}

		t1 = p1[node->axis] - node->data.children.dist;
		t2 = p2[node->axis] - node->data.children.dist;
		offset = tw->size[(int)node->axis] + SURFACE_CLIP_EPSILON - node->data.children.range;
		tmax = I_fmax( t1, t2 );
		tmin = I_fmin( t1, t2 );

		if ( tmin >= offset )
		{
			if ( tmax <= -offset )
				return 0;
			node += node->data.children.childOffset[0];
			continue;
		}
		if ( tmax <= -offset )
		{
			node += node->data.children.childOffset[1];
			continue;
		}

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}

		frac = I_fmin( frac, 1.0f );
		Vec3Lerp( p1, p2, frac, mid );
		hitNum = CM_SightTraceThroughLeafBrushNode_r( tw, node + node->data.children.childOffset[side], p1, mid, trace );
		if ( hitNum )
			return hitNum;
		frac2 = I_fmax( frac2, 0.0f );
		Vec3Lerp( p1, p2, frac2, p1 );
		node += node->data.children.childOffset[1 - side];
	}

	return 0;
}

/*
=============
CM_SightTraceThroughLeafBrushNode
=============
*/
static int CM_SightTraceThroughLeafBrushNode( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	vec3_t absmin;
	vec3_t absmax;
	cLeafBrushNode_s *node;

	Vec3Sub( leaf->mins, tw->size, absmin );
	Vec3Add( leaf->maxs, tw->size, absmax );
	if ( CM_TraceBox( &tw->extents, absmin, absmax, 1.0f ) )
		return 0;

	node = &cm.leafbrushNodes[leaf->leafBrushNode];
	return CM_SightTraceThroughLeafBrushNode_r( tw, node, tw->extents.start, tw->extents.end, trace );
}

/*
=============
CM_SightTraceThroughLeaf
=============
*/
static int CM_SightTraceThroughLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int hitNum;
	int k;
	const CollisionAabbTree *aabbTree;

	if ( (leaf->brushContents & tw->contents) != 0 )
	{
		hitNum = CM_SightTraceThroughLeafBrushNode( tw, leaf, trace );
		if ( hitNum )
			return hitNum;
	}
	if ( (leaf->terrainContents & tw->contents) != 0 )
	{
		for ( k = 0; k < leaf->collAabbCount; ++k )
		{
			aabbTree = &cm.aabbTrees[leaf->firstCollAabbIndex + k];
			_mm_prefetch( (const char *)aabbTree, _MM_HINT_T0 );
			CM_SightTraceThroughAabbTree( tw, aabbTree, trace );
			if ( trace->fraction != 1.0f )
				return cm.numBrushes + leaf->firstCollAabbIndex + k + 1;
		}
	}
	return 0;
}

/*
=============
CM_SightTraceSphereThroughSphere
=============
*/
static int CM_SightTraceSphereThroughSphere( const traceWork_t *tw, const float *vStart, const float *vEnd, const float *vStationary, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEntry;

	(void)vEnd;
	Vec3Sub( vStart, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec3LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
		return 0;

	fB = Vec3Dot( tw->delta, vDelta );
	if ( fB >= 0.0f )
		return 1;

	fA = tw->deltaLenSq;
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + (fB * SURFACE_CLIP_EPSILON) / fDeltaLen;
	return fEntry >= trace->fraction;
}

/*
=============
CM_SightTraceCylinderThroughCylinder
=============
*/
static int CM_SightTraceCylinderThroughCylinder( const traceWork_t *tw, const float *vStationary, float fStationaryHalfHeight, float radius, trace_t *trace )
{
	vec3_t vDelta;
	vec3_t vNormal;
	float fRadiusSqrd;
	float fC;
	float fB;
	float fA;
	float fDiscriminant;
	float fDeltaLen;
	float fEpsilon;
	float fEntry;
	float fTotalHeight;
	float fHitHeight;

	Vec3Sub( tw->extents.start, vStationary, vDelta );
	fRadiusSqrd = (tw->radius + radius) * (tw->radius + radius);
	fC = Vec2LengthSq( vDelta ) - fRadiusSqrd;
	if ( fC <= 0.0f )
	{
		fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
		if ( I_fabs( vDelta[2] ) > fTotalHeight )
			return 1;
		return 0;
	}

	fB = vDelta[1] * tw->delta[1] + vDelta[0] * tw->delta[0];
	if ( fB >= 0.0f )
		return 1;

	fA = Vec2LengthSq( tw->delta );
	fDiscriminant = fB * fB - fA * fC;
	if ( fDiscriminant < 0.0f )
		return 1;

	vDelta[2] = 0.0f;
	fDeltaLen = Vec3NormalizeTo( vDelta, vNormal );
	fEpsilon = (fB * SURFACE_CLIP_EPSILON) / fDeltaLen;
	fEntry = (-fB - I_sqrt( fDiscriminant )) / fA + fEpsilon;
	if ( fEntry >= trace->fraction )
		return 1;

	fHitHeight = (fEntry - fEpsilon) * tw->delta[2] + tw->extents.start[2] - vStationary[2];
	fTotalHeight = tw->size[2] - tw->radius + fStationaryHalfHeight;
	if ( I_fabs( fHitHeight ) > fTotalHeight )
		return 1;
	return 0;
}

/*
=============
CM_SightTraceCapsuleThroughCapsule
=============
*/
static int CM_SightTraceCapsuleThroughCapsule( const traceWork_t *tw, trace_t *trace )
{
	int i;
	vec3_t starttop;
	vec3_t startbottom;
	vec3_t endtop;
	vec3_t endbottom;
	vec3_t offset;
	vec3_t symetricSize[2];
	float halfwidth;
	float halfheight;
	float radius;
	float offs;
	vec3_t top;
	vec3_t bottom;

	if ( tw->bounds[0][0] > tw->threadInfo.box_model->maxs[0] + 1.0f
	  || tw->bounds[0][1] > tw->threadInfo.box_model->maxs[1] + 1.0f
	  || tw->bounds[0][2] > tw->threadInfo.box_model->maxs[2] + 1.0f
	  || tw->bounds[1][0] < tw->threadInfo.box_model->mins[0] - 1.0f
	  || tw->bounds[1][1] < tw->threadInfo.box_model->mins[1] - 1.0f
	  || tw->bounds[1][2] < tw->threadInfo.box_model->mins[2] - 1.0f )
	{
		return 0;
	}

	Vec3Copy( tw->extents.start, starttop );
	starttop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.start, startbottom );
	startbottom[2] -= tw->offsetZ;
	Vec3Copy( tw->extents.end, endtop );
	endtop[2] += tw->offsetZ;
	Vec3Copy( tw->extents.end, endbottom );
	endbottom[2] -= tw->offsetZ;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (tw->threadInfo.box_model->mins[i] + tw->threadInfo.box_model->maxs[i]) * 0.5f;
		symetricSize[0][i] = tw->threadInfo.box_model->mins[i] - offset[i];
		symetricSize[1][i] = tw->threadInfo.box_model->maxs[i] - offset[i];
	}
	halfwidth = symetricSize[1][0];
	halfheight = symetricSize[1][2];
	radius = (halfwidth > halfheight) ? halfheight : halfwidth;
	offs = halfheight - radius;

	Vec3Copy( offset, top );
	top[2] += offs;
	Vec3Copy( offset, bottom );
	bottom[2] -= offs;

	if ( startbottom[2] > top[2] )
	{
		if ( !CM_SightTraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace ) )
			return -1;
		if ( tw->delta[2] >= 0.0f )
			return 0;
	}
	else if ( starttop[2] < bottom[2] )
	{
		if ( !CM_SightTraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace ) )
			return -1;
		if ( tw->delta[2] <= 0.0f )
			return 0;
	}

	if ( !CM_SightTraceCylinderThroughCylinder( tw, offset, offs, radius, trace ) )
		return -1;

	if ( endbottom[2] > top[2] )
	{
		if ( startbottom[2] <= top[2] )
		{
			if ( !CM_SightTraceSphereThroughSphere( tw, startbottom, endbottom, top, radius, trace ) )
				return -1;
		}
	}
	else if ( endtop[2] < bottom[2] )
	{
		if ( starttop[2] >= bottom[2] )
		{
			if ( !CM_SightTraceSphereThroughSphere( tw, starttop, endtop, bottom, radius, trace ) )
				return -1;
		}
	}

	return 0;
}

/*
=============
CM_SightTraceThroughTree
=============
*/
static int CM_SightTraceThroughTree( const traceWork_t *tw, int num, const float *p1_, const float *p2, trace_t *trace )
{
	cNode_t *node;
	cplane_t *plane;
	float t1;
	float t2;
	float offset;
	float frac;
	float frac2;
	float invDist;
	vec3_t mid;
	int side;
	vec3_t p1;
	int hitNum;
	float diff;
	float absDiff;
	float t;

	p1[0] = p1_[0];
	p1[1] = p1_[1];
	p1[2] = p1_[2];

	while ( num >= 0 )
	{
		node = &cm.nodes[num];
		plane = node->plane;
		if ( plane->type < 3 )
		{
			t1 = p1[plane->type] - plane->dist;
			t2 = p2[plane->type] - plane->dist;
			offset = tw->size[(int)plane->type] + SURFACE_CLIP_EPSILON;
		}
		else
		{
			t1 = Vec3Dot( p1, plane->normal ) - plane->dist;
			t2 = Vec3Dot( plane->normal, p2 ) - plane->dist;
			if ( tw->isPoint )
				offset = SURFACE_CLIP_EPSILON;
			else
				offset = tw->boundingRadius + SURFACE_CLIP_EPSILON;
		}

		if ( I_fmin( t1, t2 ) >= offset )
		{
			num = node->children[0];
			continue;
		}
		if ( I_fmax( t1, t2 ) <= -offset )
		{
			num = node->children[1];
			continue;
		}

		diff = t2 - t1;
		absDiff = I_fabs( diff );
		if ( absDiff > TRACE_EPSILON )
		{
			t = I_fsel( diff, -t1, t1 );
			invDist = 1.0f / absDiff;
			frac2 = (t - offset) * invDist;
			frac = (t + offset) * invDist;
			side = (diff >= 0.0f);
		}
		else
		{
			side = 0;
			frac = 1.0f;
			frac2 = 0.0f;
		}

		frac = I_fmin( frac, 1.0f );
		Vec3Lerp( p1, p2, frac, mid );
		hitNum = CM_SightTraceThroughTree( tw, node->children[side], p1, mid, trace );
		if ( hitNum )
			return hitNum;
		frac2 = I_fmax( frac2, 0.0f );
		Vec3Lerp( p1, p2, frac2, p1 );
		num = node->children[side ^ 1];
	}

	cLeaf_t *leaf = &cm.leafs[-1 - num];
	return CM_SightTraceThroughLeaf( tw, leaf, trace );
}

/*
=============
collide_segment_triangle
=============
*/
bool collide_segment_triangle( const float *p0, const float *u0, const float *v0, const float *v1, const float *v2, float maxT, float *outT )
{
	vec3_t c0;
	vec3_t c1;
	vec3_t c2;
	vec3_t cr_c0_c1;
	vec3_t rs;
	vec3_t cr_rs_c2;
	float det;
	float t_;
	float a_;
	float b_;

	Vec3Sub( v1, v0, c0 );
	Vec3Sub( v2, v0, c1 );
	Vec3Negate( u0, c2 );
	Vec3Cross( c0, c1, cr_c0_c1 );
	det = Vec3Dot( cr_c0_c1, c2 );
	if ( I_fabs( det ) < 0.0001f )
		return false;

	Vec3Sub( p0, v0, rs );
	t_ = Vec3Dot( cr_c0_c1, rs ) / det;
	if ( t_ < 0.0f || t_ > maxT )
		return false;

	Vec3Cross( rs, c2, cr_rs_c2 );
	a_ = -Vec3Dot( cr_rs_c2, c1 ) / det;
	if ( a_ < 0.0f )
		return false;

	b_ = Vec3Dot( cr_rs_c2, c0 ) / det;
	if ( b_ >= 0.0f && a_ + b_ <= 1.0f )
	{
		*outT = t_;
		return true;
	}
	return false;
}

/*
=============
CM_SightTraceThroughTempBrush
=============
*/
static int CM_SightTraceThroughTempBrush( const traceWork_t *tw, trace_t *trace )
{
	PhysGeomList *geoms;
	unsigned int i;

	geoms = *tw->threadInfo.geoms;
	for ( i = 0; i < geoms->count; ++i )
	{
		const cbrush_t *brush = (const cbrush_t *)geoms->geoms[i].brush;
		if ( CM_SightTraceThroughBrush( tw, brush, 1, trace ) )
			return -1;
	}
	return 0;
}

/*
=============
CM_Trace
=============
*/
void CM_Trace( trace_t *results, const float *start, const float *end, const float *mins, const float *maxs, clipHandle_t model, int brushmask, const col_prim_t *prims, int nprims )
{
	int i;
	cmodel_t *cmod;
	traceWork_t tw;
	vec3_t offset;
	float start_[4];
	float end_[4];

	cmod = CM_ClipHandleToModel( model );
	tw.contents = brushmask;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (mins[i] + maxs[i]) * 0.5f;
		tw.size[i] = maxs[i] - offset[i];
		tw.extents.start[i] = start[i] + offset[i];
		tw.extents.end[i] = end[i] + offset[i];
		tw.midpoint[i] = (tw.extents.start[i] + tw.extents.end[i]) * 0.5f;
		tw.delta[i] = tw.extents.end[i] - tw.extents.start[i];
		tw.halfDelta[i] = tw.delta[i] * 0.5f;
		tw.halfDeltaAbs[i] = I_fabs( tw.halfDelta[i] );
	}
	CM_CalcTraceExtents( &tw.extents );

	tw.deltaLenSq = Vec3LengthSq( tw.delta );
	tw.deltaLen = I_sqrt( tw.deltaLenSq );
	tw.radius = (tw.size[0] > tw.size[2]) ? tw.size[2] : tw.size[0];
	tw.boundingRadius = Vec3Length( tw.size );
	tw.offsetZ = tw.size[2] - tw.radius;

	for ( i = 0; i < 2; ++i )
	{
		if ( tw.extents.start[i] < tw.extents.end[i] )
		{
			tw.bounds[0][i] = tw.extents.start[i] - tw.radius;
			tw.bounds[1][i] = tw.extents.end[i] + tw.radius;
		}
		else
		{
			tw.bounds[0][i] = tw.extents.end[i] - tw.radius;
			tw.bounds[1][i] = tw.extents.start[i] + tw.radius;
		}
	}
	if ( tw.extents.start[2] < tw.extents.end[2] )
	{
		tw.bounds[0][2] = tw.extents.start[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.end[2] + tw.offsetZ + tw.radius;
	}
	else
	{
		tw.bounds[0][2] = tw.extents.end[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.start[2] + tw.offsetZ + tw.radius;
	}

	CM_SetAxialCullOnly( &tw );
	CM_GetTraceThreadInfo( &tw.threadInfo );

	if ( Vec3Compare( start, end ) )
	{
		tw.isPoint = false;
		tw.doublesided = false;
		if ( model )
		{
			if ( model == CAPSULE_MODEL_HANDLE )
			{
				if ( tw.contents & tw.threadInfo.box_brush->contents )
					CM_TestCapsuleInCapsule( &tw, results );
			}
			else if ( model == TEMP_BRUSH_MODEL_HANDLE )
			{
				if ( !results->allsolid )
					CM_TestInTempBrush( &tw, results );
			}
			else if ( !results->allsolid )
			{
				CM_TestInLeaf( &tw, &cmod->leaf, results );
			}
		}
		else
		{
			CM_PositionTest( &tw, results, prims, nprims );
		}
	}
	else
	{
		tw.isPoint = (tw.size[0] + tw.size[1] + tw.size[2]) == 0.0f;
		tw.radiusOffset[0] = tw.radius;
		tw.doublesided = false;
		tw.radiusOffset[1] = tw.radius;
		tw.radiusOffset[2] = tw.radius + tw.offsetZ;

		if ( model )
		{
			if ( model == CAPSULE_MODEL_HANDLE )
			{
				if ( tw.contents & tw.threadInfo.box_brush->contents )
					CM_TraceCapsuleThroughCapsule( &tw, results );
			}
			else if ( model == TEMP_BRUSH_MODEL_HANDLE )
			{
				CM_TraceThroughTempBrush( &tw, results );
			}
			else
			{
				CM_TraceThroughLeaf( &tw, &cmod->leaf, results );
			}
		}
		else
		{
			Vec3Copy( tw.extents.start, start_ );
			start_[3] = 0.0f;
			Vec3Copy( tw.extents.end, end_ );
			end_[3] = results->fraction;
			if ( nprims )
				CM_TraceThroughPrimitives( &tw, results, prims, nprims );
			else
				CM_TraceThroughTree( &tw, 0, start_, end_, results );
		}
	}

	if ( !results->walkable && !results->startsolid )
		results->walkable = (results->normal[2] >= MIN_WALK_NORMAL);
}

/*
=============
CM_BoxTrace
=============
*/
void CM_BoxTrace( trace_t *results, const float *start, const float *end, const float *mins, const float *maxs, clipHandle_t model, int brushmask, const col_prim_t *prims, int nprims )
{
	memset( results, 0, sizeof( *results ) );
	results->fraction = 1.0f;
	results->boneIndex = UNDEFINED_LOCAL_BONE;
	CM_Trace( results, start, end, mins, maxs, model, brushmask, prims, nprims );
}

/*
=============
CM_BoxSightTrace
=============
*/
int CM_BoxSightTrace( int oldHitNum, const float *start, const float *end, const float *mins, const float *maxs, clipHandle_t model, int brushmask )
{
	int i;
	vec3_t dir;
	cmodel_t *cmod;
	traceWork_t tw;
	vec3_t offset;
	trace_t trace;
	int hitNum;

	Vec3Sub( end, start, dir );
	cmod = CM_ClipHandleToModel( model );
	trace.fraction = 1.0f;
	tw.contents = brushmask;
	trace.startsolid = false;
	trace.allsolid = false;

	for ( i = 0; i < 3; ++i )
	{
		offset[i] = (mins[i] + maxs[i]) * 0.5f;
		tw.size[i] = maxs[i] - offset[i];
		tw.extents.start[i] = start[i] + offset[i];
		tw.extents.end[i] = end[i] + offset[i];
		tw.midpoint[i] = (tw.extents.start[i] + tw.extents.end[i]) * 0.5f;
		tw.delta[i] = tw.extents.end[i] - tw.extents.start[i];
		tw.halfDelta[i] = tw.delta[i] * 0.5f;
		tw.halfDeltaAbs[i] = I_fabs( tw.halfDelta[i] );
	}
	CM_CalcTraceExtents( &tw.extents );

	tw.deltaLenSq = Vec3LengthSq( tw.delta );
	tw.deltaLen = I_sqrt( tw.deltaLenSq );
	tw.radius = (tw.size[0] > tw.size[2]) ? tw.size[2] : tw.size[0];
	tw.boundingRadius = Vec3Length( tw.size );
	tw.offsetZ = tw.size[2] - tw.radius;

	for ( i = 0; i < 2; ++i )
	{
		if ( tw.extents.start[i] < tw.extents.end[i] )
		{
			tw.bounds[0][i] = tw.extents.start[i] - tw.radius;
			tw.bounds[1][i] = tw.extents.end[i] + tw.radius;
		}
		else
		{
			tw.bounds[0][i] = tw.extents.end[i] - tw.radius;
			tw.bounds[1][i] = tw.extents.start[i] + tw.radius;
		}
	}
	if ( tw.extents.start[2] < tw.extents.end[2] )
	{
		tw.bounds[0][2] = tw.extents.start[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.end[2] + tw.offsetZ + tw.radius;
	}
	else
	{
		tw.bounds[0][2] = tw.extents.end[2] - tw.offsetZ - tw.radius;
		tw.bounds[1][2] = tw.extents.start[2] + tw.offsetZ + tw.radius;
	}

	CM_SetAxialCullOnly( &tw );
	tw.isPoint = (tw.size[0] + tw.size[1] + tw.size[2]) == 0.0f;
	tw.radiusOffset[0] = tw.radius;
	tw.radiusOffset[1] = tw.radius;
	tw.doublesided = false;
	tw.radiusOffset[2] = tw.radius + tw.offsetZ;

	CM_GetTraceThreadInfo( &tw.threadInfo );

	if ( model )
	{
		if ( model == CAPSULE_MODEL_HANDLE )
		{
			if ( tw.contents & tw.threadInfo.box_brush->contents )
				return CM_SightTraceCapsuleThroughCapsule( &tw, &trace );
			return 0;
		}
		if ( model == TEMP_BRUSH_MODEL_HANDLE )
			return CM_SightTraceThroughTempBrush( &tw, &trace );
		return CM_SightTraceThroughLeaf( &tw, &cmod->leaf, &trace );
	}

	if ( oldHitNum > 0 )
	{
		--oldHitNum;
		if ( oldHitNum < cm.numBrushes )
		{
			hitNum = CM_SightTraceThroughBrush( &tw, &cm.brushes[oldHitNum], oldHitNum, &trace );
			if ( hitNum )
				return hitNum;
		}
	}

	return CM_SightTraceThroughTree( &tw, 0, tw.extents.start, tw.extents.end, &trace );
}
