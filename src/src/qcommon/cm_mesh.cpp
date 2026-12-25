/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/surfaceflags.h"
#include "cm_local.h"
#include "threads_interlock_pc.h"
#include "../database/db_assettypes.h"

#define MESH_CLIP_EPSILON 0.125f
#define TRACE_NORMAL_EPSILON 0.002f

int marker_cm_mesh;

bool collide_segment_triangle( const float *p0, const float *u0, const float *v0, const float *v1, const float *v2, float maxT, float *outT );

enum SphereEdgeTraceResult
{
	SPHERE_HITS_EDGE = 0,
	SPHERE_MISSES_EDGE = 1,
	SPHERE_MAY_HIT_V0 = 2,
	SPHERE_MAY_HIT_V1 = 3,
};

/*
=============
CM_CullBox
=============
*/
static __forceinline bool CM_CullBox( const traceWork_t *tw, const hybrid_vector origin, const hybrid_vector halfSize )
{
	float delta[3];
	float size[3];

	Vec3Sub( tw->midpoint, origin, delta );
	Vec3Add( tw->size, halfSize, size );

	if ( I_fabs( delta[0] ) > tw->halfDeltaAbs[0] + size[0] )
		return true;
	if ( I_fabs( delta[1] ) > tw->halfDeltaAbs[1] + size[1] )
		return true;
	if ( I_fabs( delta[2] ) > tw->halfDeltaAbs[2] + size[2] )
		return true;

	if ( tw->axialCullOnly )
		return false;

	if ( I_fabs( delta[2] * tw->halfDelta[1] - tw->halfDelta[2] * delta[1] ) > tw->halfDeltaAbs[2] * size[1] + tw->halfDeltaAbs[1] * size[2] )
		return true;
	if ( I_fabs( tw->halfDelta[2] * delta[0] - delta[2] * tw->halfDelta[0] ) > tw->halfDeltaAbs[2] * size[0] + tw->halfDeltaAbs[0] * size[2] )
		return true;
	float d = I_fabs( delta[1] * tw->halfDelta[0] - delta[0] * tw->halfDelta[1] );
	float r = tw->halfDeltaAbs[1] * size[0] + size[1] * tw->halfDeltaAbs[0];
	if ( d > r )
		return true;

	return false;
}

/*
=============
CM_IsEdgeWalkable
=============
*/
static bool CM_IsEdgeWalkable( int triIndex, int edgeIndex )
{
	int bit;

	bit = 3 * triIndex + edgeIndex;
	return (cm.triEdgeIsWalkable[bit >> 3] & (1 << (bit & 7))) != 0;
}

/*
=============
CM_CountWalkableTriangleEdges
=============
*/
// Dead-code reconstruction (not original source)
int CM_CountWalkableTriangleEdges( int triIndex )
{
	int walkable = 0;
	int edge;
	if ( triIndex < 0 || triIndex >= cm.triCount || !cm.triEdgeIsWalkable )
		return 0;
	for ( edge = 0; edge < 3; ++edge )
	{
		int bit = 3 * triIndex + edge;
		if ( cm.triEdgeIsWalkable[bit >> 3] & (1 << (bit & 7)) )
			++walkable;
	}
	return walkable;
}

/*
=============
CM_TracePointThroughTriangle
=============
*/
void CM_TracePointThroughTriangle( const traceWork_t *tw, const unsigned short *indices, trace_t *trace )
{
	const float *v0;
	float v0_start[3];
	float v0_v1[3];
	float v0_v2[3];
	float triNormalScaledByAreaX2[3];
	float tracePlaneScaledNormal[3];
	float projTriAreaScaledByTraceLenX2;
	float t;
	float negativeU;
	float v;

	v0 = cm.verts[indices[0]];
	Vec3Sub( v0, cm.verts[indices[1]], v0_v1 );
	Vec3Sub( v0, cm.verts[indices[2]], v0_v2 );

	Vec3Cross( v0_v2, v0_v1, triNormalScaledByAreaX2 );
	projTriAreaScaledByTraceLenX2 = Vec3Dot( tw->delta, triNormalScaledByAreaX2 );
	if ( projTriAreaScaledByTraceLenX2 >= 0.0f )
		return;

	Vec3Sub( v0, tw->extents.start, v0_start );
	t = Vec3Dot( v0_start, triNormalScaledByAreaX2 );
	if ( t > 0.0f || t <= projTriAreaScaledByTraceLenX2 * trace->fraction )
		return;

	Vec3Cross( tw->delta, v0_start, tracePlaneScaledNormal );
	negativeU = Vec3Dot( tracePlaneScaledNormal, v0_v1 );
	if ( negativeU > 0.0f || projTriAreaScaledByTraceLenX2 > negativeU )
		return;

	v = Vec3Dot( tracePlaneScaledNormal, v0_v2 );
	if ( v < 0.0f || negativeU - v < projTriAreaScaledByTraceLenX2 )
		return;

	trace->walkable = false;
	Vec3NormalizeTo( triNormalScaledByAreaX2, trace->normal );
	trace->fraction = t / projTriAreaScaledByTraceLenX2;
}

/*
=============
CM_TraceSphereThroughEdge
=============
*/
static SphereEdgeTraceResult CM_TraceSphereThroughEdge( const traceWork_t *tw, const float *sphereStart, const float *edgeStart, const float *edgeDir, trace_t *trace )
{
	float startDiff[3];
	float crossDir[3];
	float crossDiff[3];
	float hitDelta[3];
	float hitNormal[3];
	float radius;
	float radiusSq;
	float crossDirLenSq;
	float distDot;
	float disc;
	float edgeLenSq;
	float halfSpan;
	float tNumer;
	float tCenter;
	float tMax;
	float frac;
	float edgeProj;
	float scale;

	Vec3Sub( sphereStart, edgeStart, startDiff );
	Vec3Cross( edgeDir, tw->delta, crossDir );
	distDot = Vec3Dot( startDiff, crossDir );
	crossDirLenSq = Vec3LengthSq( crossDir );
	radius = tw->radius + MESH_CLIP_EPSILON;
	radiusSq = radius * radius;
	disc = radiusSq * crossDirLenSq - distDot * distDot;
	if ( disc <= 0.0f )
		return SPHERE_MISSES_EDGE;

	edgeLenSq = Vec3LengthSq( edgeDir );
	halfSpan = I_sqrt( disc * edgeLenSq ) / crossDirLenSq;
	Vec3Cross( startDiff, edgeDir, crossDiff );
	tNumer = Vec3Dot( crossDiff, crossDir );
	tCenter = tNumer / crossDirLenSq;
	tMax = tCenter + halfSpan;
	if ( tMax < 0.0f )
		return SPHERE_MISSES_EDGE;

	frac = tCenter - halfSpan;
	if ( frac >= trace->fraction )
		return SPHERE_MISSES_EDGE;

	if ( frac < 0.0f )
	{
		float solidDisc;

		edgeProj = -Vec3Dot( edgeDir, startDiff );
		if ( edgeProj <= 0.0f )
			return SPHERE_MAY_HIT_V0;
		if ( edgeLenSq <= edgeProj )
			return SPHERE_MAY_HIT_V1;

		scale = edgeProj / edgeLenSq;
		Vec3Mad( startDiff, scale, edgeDir, hitNormal );
		if ( Vec3Dot( hitNormal, tw->delta ) >= 0.0f )
			return SPHERE_MISSES_EDGE;

		Vec3NormalizeTo( hitNormal, trace->normal );
		trace->fraction = 0.0f;
		solidDisc = tw->radius * tw->radius * crossDirLenSq - distDot * distDot;
		trace->startsolid = (tNumer * tNumer < solidDisc * edgeLenSq);
		return SPHERE_HITS_EDGE;
	}

	Vec3Mad( startDiff, frac, tw->delta, hitDelta );
	edgeProj = -Vec3Dot( edgeDir, hitDelta );
	if ( edgeProj <= 0.0f )
		return SPHERE_MAY_HIT_V0;
	if ( edgeLenSq <= edgeProj )
		return SPHERE_MAY_HIT_V1;

	scale = edgeProj / edgeLenSq;
	Vec3Mad( hitDelta, scale, edgeDir, hitNormal );
	Vec3Scale( hitNormal, 1.0f / radius, trace->normal );
	trace->fraction = frac;
	return SPHERE_HITS_EDGE;
}

/*
=============
CM_TraceSphereThroughVertex
=============
*/
static void CM_TraceSphereThroughVertex( const traceWork_t *tw, bool isWalkable, const float *sphereStart, const float *vertex, trace_t *trace )
{
	float startDiff[3];
	float b;
	float deltaLenSq;
	double radius;
	float c;
	float a;
	float bSq;
	float disc;
	float invRadius;
	float refine;

	Vec3Sub( sphereStart, vertex, startDiff );
	b = Vec3Dot( tw->delta, startDiff );
	if ( b >= 0.0f )
		return;

	deltaLenSq = Vec3LengthSq( startDiff );

	radius = tw->radius + MESH_CLIP_EPSILON;
	c = deltaLenSq - radius * radius;
	if ( c <= 0.0f )
	{
		float radiusSq;

		b = 1.0f / I_sqrt( deltaLenSq );
		Vec3Scale( startDiff, b, trace->normal );
		trace->walkable = isWalkable;
		trace->fraction = 0.0f;
		radiusSq = tw->radius * tw->radius;
		if ( deltaLenSq < radiusSq )
			trace->startsolid = true;
		return;
	}

	a = tw->deltaLenSq;

	bSq = b * b;
	disc = bSq - a * c;
	if ( disc < bSq * 0.001f )
		return;

	b = (-I_sqrt( disc ) - b) / a;
	if ( b >= trace->fraction )
		return;

	Vec3Mad( startDiff, b, tw->delta, trace->normal );
	invRadius = 1.0f / (tw->radius + MESH_CLIP_EPSILON);
	Vec3Scale( trace->normal, invRadius, trace->normal );
	refine = (3.0f - Vec3LengthSq( trace->normal )) * 0.5f;
	Vec3Scale( trace->normal, refine, trace->normal );

	trace->fraction = b;
	trace->walkable = isWalkable;
}

/*
=============
CM_TraceCapsuleThroughTriangle
=============
*/
static void CM_TraceCapsuleThroughTriangle( const traceWork_t *tw, int triIndex, const unsigned short *indices, trace_t *trace )
{
	const float *v0;
	const float *v1;
	const float *v2;
	float e0[3];
	float e1[3];
	float e2[3];
	float unnormNormal[3];
	float normal[3];
	float sphereStart[3];
	float contactPoint[3];
	float startDiff[3];
	float cross[3];
	float det;
	float normalLen;
	float offsetZ;
	float dist;
	float frac;
	float u;
	float v;
	bool startsolid;
	bool hitEdge;
	const float *vertex;
	bool isWalkable;
	SphereEdgeTraceResult res;

	v0 = cm.verts[indices[0]];
	v1 = cm.verts[indices[1]];
	v2 = cm.verts[indices[2]];

	Vec3Sub( v0, v1, e0 );
	Vec3Sub( v0, v2, e1 );

	Vec3Cross( e1, e0, unnormNormal );
	det = Vec3Dot( unnormNormal, tw->delta );
	if ( det >= 0.0f )
		return;

	normalLen = Vec3NormalizeTo( unnormNormal, normal );
	Vec3Copy( tw->extents.start, sphereStart );
	offsetZ = I_fsel( normal[2], tw->offsetZ, -tw->offsetZ );
	sphereStart[2] -= offsetZ;

	Vec3Mad( sphereStart, -tw->radius, normal, contactPoint );
	Vec3Sub( contactPoint, v0, startDiff );

	dist = Vec3Dot( startDiff, normal );
	if ( dist < 0.0f )
	{
		float centerDist;
		float radiusSq;

		Vec3Sub( sphereStart, v0, startDiff );
		centerDist = Vec3Dot( startDiff, normal );
		radiusSq = tw->radius * tw->radius;
		if ( centerDist * centerDist >= radiusSq )
			return;
		startsolid = true;
		Vec3Mad( startDiff, -centerDist, normal, startDiff );
		frac = 0.0f;
	}
	else
	{
		frac = -((dist - MESH_CLIP_EPSILON) * normalLen / det);
		if ( frac >= trace->fraction )
			return;
		startsolid = false;
	}

	Vec3Cross( tw->delta, startDiff, cross );
	hitEdge = false;
	isWalkable = true;
	vertex = NULL;

	u = Vec3Dot( cross, e0 );
	if ( u < 0.0f )
	{
		hitEdge = true;
		res = CM_TraceSphereThroughEdge( tw, sphereStart, v0, e0, trace );
		if ( res == SPHERE_HITS_EDGE )
		{
			trace->walkable = CM_IsEdgeWalkable( triIndex, 2 );
			return;
		}
		if ( res != SPHERE_MISSES_EDGE )
		{
			vertex = (res == SPHERE_MAY_HIT_V0) ? v0 : v1;
			isWalkable &= CM_IsEdgeWalkable( triIndex, 2 );
		}
	}

	v = Vec3Dot( cross, e1 );
	if ( v > 0.0f )
	{
		hitEdge = true;
		res = CM_TraceSphereThroughEdge( tw, sphereStart, v0, e1, trace );
		if ( res == SPHERE_HITS_EDGE )
		{
			trace->walkable = CM_IsEdgeWalkable( triIndex, 1 );
			return;
		}
		if ( res != SPHERE_MISSES_EDGE )
		{
			vertex = (res == SPHERE_MAY_HIT_V0) ? v0 : v2;
			isWalkable &= CM_IsEdgeWalkable( triIndex, 1 );
		}
	}

	if ( v - u < det )
	{
		hitEdge = true;
		Vec3Sub( v1, v2, e2 );
		res = CM_TraceSphereThroughEdge( tw, sphereStart, v1, e2, trace );
		if ( res == SPHERE_HITS_EDGE )
		{
			trace->walkable = CM_IsEdgeWalkable( triIndex, 0 );
			return;
		}
		if ( res != SPHERE_MISSES_EDGE )
		{
			vertex = (res == SPHERE_MAY_HIT_V0) ? v1 : v2;
			isWalkable &= CM_IsEdgeWalkable( triIndex, 0 );
		}
	}

	if ( !hitEdge )
	{
		Vec3Copy( normal, trace->normal );
		trace->walkable = false;
		trace->fraction = I_fmax( 0.0f, frac );
		trace->startsolid = startsolid;
		return;
	}

	if ( vertex )
		CM_TraceSphereThroughVertex( tw, isWalkable, sphereStart, vertex, trace );
}

/*
=============
CM_ClosestPointOnTri
=============
*/
static void CM_ClosestPointOnTri( const float *pt, const float *v0, const float *e0, const float *e1, float a00, float a01, float a11, float *ptOnTri )
{
	float diff[3];
	float b0;
	float b1;
	float det;
	float s;
	float t;
	float numer;
	float denom;

	Vec3Sub( pt, v0, diff );

	b0 = Vec3Dot( e0, diff );
	b1 = Vec3Dot( e1, diff );
	det = a00 * a11 - a01 * a01;
	s = a01 * b1 - a11 * b0;
	t = a01 * b0 - a00 * b1;

	if ( t + s <= det )
	{
		if ( s < 0.0f )
		{
			if ( t < 0.0f )
			{
				/* Region 4: outside both edge 0 and edge 1 near v0 */
				s = 0.0f;
				t = 0.0f;
				if ( b0 < 0.0f )
					goto clampEdge0;
				if ( b1 < 0.0f )
					goto clampEdge1;
			}
			else
			{
				/* Region 3: outside edge 1 */
				goto clampEdge1;
			}
		}
		else if ( t < 0.0f )
		{
			/* Region 5: outside edge 0 */
			goto clampEdge0;
		}
		else
		{
			/* Region 0: interior of triangle */
			float invDet = 1.0f / det;
			s *= invDet;
			t *= invDet;
		}
	}
	else if ( s < 0.0f )
	{
		/* Region 2: near vertex v0 + e1 */
		double edgeDot;
		s = 0.0f;
		t = 1.0f;
		edgeDot = a11 + b1;
		if ( edgeDot > 0.0 )
		{
clampEdge1:
			s = 0.0f;
			if ( b1 >= 0.0f )
				t = 0.0f;
			else if ( -b1 >= a11 )
				t = 1.0f;
			else
				t = -b1 / a11;
		}
		else if ( a01 + b0 < edgeDot )
		{
			goto hypotenuse;
		}
	}
	else if ( t < 0.0f )
	{
		/* Region 6: near vertex v0 + e0 */
		double edgeDot;
		s = 1.0f;
		t = 0.0f;
		edgeDot = a00 + b0;
		if ( edgeDot > 0.0 )
		{
clampEdge0:
			t = 0.0f;
			if ( b0 >= 0.0f )
				s = 0.0f;
			else if ( -b0 >= a00 )
				s = 1.0f;
			else
				s = -b0 / a00;
		}
		else if ( a01 + b1 < edgeDot )
		{
			goto hypotenuse;
		}
	}
	else
	{
		/* Region 1: outside hypotenuse (s + t = 1) */
hypotenuse:
		numer = a11 - a01 + b1 - b0;
		if ( numer < 0.0f )
		{
			s = 0.0f;
			t = 1.0f;
		}
		else
		{
			denom = a00 - 2.0f * a01 + a11;
			if ( numer >= denom )
			{
				s = 1.0f;
				t = 0.0f;
			}
			else
			{
				s = numer / denom;
				t = 1.0f - s;
			}
		}
	}

	Vec3MadMad( v0, s, e0, t, e1, ptOnTri );
}

/*
=============
CM_IsPointOverTriangle
=============
*/
static bool CM_IsPointOverTriangle( const float *pt, const float *v0, const float *e0, const float *e1, double a00, double a01, double a11, double det )
{
	float diff[3];
	double b0;
	double b1;
	double s;
	double t;

	diff[0] = v0[0] - pt[0];
	diff[1] = v0[1] - pt[1];
	diff[2] = v0[2] - pt[2];

	b0 = Vec3Dot( e0, diff );
	b1 = Vec3Dot( e1, diff );
	s = b1 * a01 - b0 * a11;
	if ( s < 0.0 )
		return false;

	t = b0 * a01 - b1 * a00;
	return t >= 0.0 && s + t <= det;
}

/*
=============
CM_DistanceSquaredFromPointToTriangle
=============
*/
static float CM_DistanceSquaredFromPointToTriangle( const float *pt, const unsigned short *indices )
{
	const float *v0;
	const float *v1;
	const float *v2;
	float e0[3];
	float e1[3];
	float ptOnTri[3];

	v0 = cm.verts[indices[0]];
	v1 = cm.verts[indices[1]];
	v2 = cm.verts[indices[2]];

	Vec3Sub( v1, v0, e0 );
	Vec3Sub( v2, v0, e1 );

	CM_ClosestPointOnTri( pt, v0, e0, e1, Vec3LengthSq( e0 ), Vec3Dot( e0, e1 ), Vec3LengthSq( e1 ), ptOnTri );
	return Vec3DistanceSq( pt, ptOnTri );
}

/*
=============
CM_DistanceSquaredBetweenSegments
=============
*/
static float CM_DistanceSquaredBetweenSegments( const float *start0, const float *delta0, const float *start1, const float *delta1 )
{
	float diff[3];
	double a;
	double b;
	double c;
	double d;
	double e;
	double f;
	double det;
	double s0;
	double t0;

	a = Vec3LengthSq( delta0 );
	b = Vec3Dot( delta0, delta1 );
	c = Vec3LengthSq( delta1 );

	Vec3Sub( start0, start1, diff );
	d = Vec3Dot( delta0, diff );
	e = Vec3Dot( delta1, diff );
	f = Vec3LengthSq( diff );

	det = a * c - b * b;
	s0 = b * e - c * d;

	if ( s0 <= 0.0 )
	{
		if ( e <= 0.0 )
			goto clampT0;
		if ( e >= c )
			goto clampT1;
		{
			double t = e / c;
			return (float)(f + (c * t - (e + e)) * t);
		}
	}

	if ( s0 >= det )
	{
		double ePlusB = e + b;
		if ( ePlusB <= 0.0 )
			goto clampT0;
		if ( ePlusB >= c )
			goto clampT1;
		{
			double t = ePlusB / c;
			return (float)(a + (c * t - ((e + b) + (e + b))) * t + (d + d) + f);
		}
	}

	t0 = a * e - b * d;
	if ( t0 <= 0.0 )
		goto clampT0;
	if ( t0 >= det )
		goto clampT1;

	{
		double invDet = 1.0 / det;
		double t = t0 * invDet;
		double s = s0 * invDet;
		double tTerm = (c * t - (e + e)) * t;
		double dMinusBt = d - b * t;
		return (float)(tTerm + (a * s + (dMinusBt + dMinusBt)) * s + f);
	}

clampT0:
	if ( d >= 0.0 )
		return (float)f;
	if ( -d >= a )
		return (float)((d + d) + a + f);
	{
		double s = -d / a;
		return (float)((a * s + (d + d)) * s + f);
	}

clampT1:
	if ( b <= d )
		return (float)(c - (e + e) + f);
	if ( b - d >= a )
		return (float)(a + c + (d - e - b) + (d - e - b) + f);
	{
		double s = (b - d) / a;
		double db = d - b;
		return (float)((a * s + db + db) * s + c - (e + e) + f);
	}
}

/*
=============
CM_DoesCapsuleIntersectTriangle
=============
*/
static bool CM_DoesCapsuleIntersectTriangle( const float *start, const float *end, float radiusSq, const unsigned short *indices )
{
	const float *v0;
	const float *v1;
	const float *v2;
	float v2_v0[3];
	float v1_v0[3];
	float v2_v1[3];
	float delta[3];
	float pt[3];
	double a00;
	double a01;
	double a11;
	double det;
	float scaledPlaneNormal[3];
	double scaledPlaneDist;
	double scaledDist[2];
	double scaleSq;
	double cutoffDistSq;
	bool isStartCloseEnough;
	bool isEndCloseEnough;

	v0 = cm.verts[indices[0]];
	v1 = cm.verts[indices[1]];
	v2 = cm.verts[indices[2]];

	Vec3Sub( v1, v0, v1_v0 );
	Vec3Sub( v2, v0, v2_v0 );
	Vec3Cross( v1_v0, v2_v0, scaledPlaneNormal );

	scaledPlaneDist = Vec3Dot( v0, scaledPlaneNormal );
	scaledDist[0] = Vec3Dot( start, scaledPlaneNormal ) - scaledPlaneDist;
	scaledDist[1] = Vec3Dot( end, scaledPlaneNormal ) - scaledPlaneDist;

	if ( scaledDist[0] * scaledDist[1] < 0.0 )
	{
		double frac;

		a00 = Vec3LengthSq( v1_v0 );
		a01 = Vec3Dot( v1_v0, v2_v0 );
		a11 = Vec3LengthSq( v2_v0 );
		det = a00 * a11 - a01 * a01;

		frac = scaledDist[0] / (scaledDist[0] - scaledDist[1]);
		Vec3Lerp( start, end, (float)frac, pt );
		if ( CM_IsPointOverTriangle( pt, v0, v1_v0, v2_v0, a00, a01, a11, det ) )
			return true;

		scaleSq = Vec3LengthSq( scaledPlaneNormal );
		cutoffDistSq = scaleSq * radiusSq;
		isStartCloseEnough = scaledDist[0] * scaledDist[0] < cutoffDistSq;
		isEndCloseEnough = scaledDist[1] * scaledDist[1] < cutoffDistSq;
	}
	else
	{
		scaleSq = Vec3LengthSq( scaledPlaneNormal );
		cutoffDistSq = scaleSq * radiusSq;
		isStartCloseEnough = cutoffDistSq > scaledDist[0] * scaledDist[0];
		isEndCloseEnough = cutoffDistSq > scaledDist[1] * scaledDist[1];
		if ( !(isStartCloseEnough | isEndCloseEnough) )
			return false;

		a00 = Vec3LengthSq( v1_v0 );
		a01 = Vec3Dot( v1_v0, v2_v0 );
		a11 = Vec3LengthSq( v2_v0 );
		det = a00 * a11 - a01 * a01;
	}

	if ( isStartCloseEnough && CM_IsPointOverTriangle( start, v0, v1_v0, v2_v0, a00, a01, a11, det ) )
		return true;
	if ( isEndCloseEnough && CM_IsPointOverTriangle( end, v0, v1_v0, v2_v0, a00, a01, a11, det ) )
		return true;

	Vec3Sub( end, start, delta );
	if ( CM_DistanceSquaredBetweenSegments( start, delta, v0, v1_v0 ) < radiusSq )
		return true;
	if ( CM_DistanceSquaredBetweenSegments( start, delta, v0, v2_v0 ) < radiusSq )
		return true;

	Vec3Sub( v2, v1, v2_v1 );
	if ( CM_DistanceSquaredBetweenSegments( start, delta, v1, v2_v1 ) < radiusSq )
		return true;

	return false;
}

/*
=============
CM_PositionTestCapsuleInTriangle
=============
*/
static void CM_PositionTestCapsuleInTriangle( const traceWork_t *tw, const unsigned short *indices, trace_t *trace )
{
	float start[3];
	float end[3];
	float radiusSq;

	if ( tw->offsetZ != 0.0f )
	{
		start[0] = tw->extents.start[0];
		start[1] = tw->extents.start[1];
		start[2] = tw->offsetZ + tw->extents.start[2];
		end[0] = tw->extents.start[0];
		end[1] = tw->extents.start[1];
		end[2] = tw->extents.start[2] - tw->offsetZ;
		radiusSq = tw->radius * tw->radius;
		if ( CM_DoesCapsuleIntersectTriangle( start, end, radiusSq, indices ) )
		{
			trace->fraction = 0.0f;
			trace->startsolid = true;
			trace->allsolid = true;
		}
	}
	else
	{
		double radius = tw->radius;
		if ( CM_DistanceSquaredFromPointToTriangle( tw->extents.start, indices ) < (float)(radius * radius) )
		{
			trace->fraction = 0.0f;
			trace->startsolid = true;
			trace->allsolid = true;
		}
	}
}

/*
=============
CM_TraceSphereThroughBorder
=============
*/
static void CM_TraceSphereThroughBorder( const traceWork_t *tw, const CollisionBorder *border, float offsetZ, trace_t *trace )
{
	float edgeStart[3];
	float edgeEnd[3];
	float edgeDir[3];
	float sphereStart[3];
	double endPos;
	SphereEdgeTraceResult res;

	edgeStart[0] = border->distEq[0] * border->distEq[2] + border->start * border->distEq[1];
	edgeStart[1] = border->distEq[1] * border->distEq[2] - border->start * border->distEq[0];
	edgeStart[2] = border->zBase;

	endPos = border->length + border->start;
	edgeEnd[0] = (float)(border->distEq[0] * border->distEq[2] + border->distEq[1] * endPos);
	edgeEnd[1] = (float)(border->distEq[1] * border->distEq[2] - endPos * border->distEq[0]);
	edgeEnd[2] = border->zSlope * border->length + border->zBase;

	Vec3Sub( edgeStart, edgeEnd, edgeDir );
	sphereStart[0] = tw->extents.start[0];
	sphereStart[1] = tw->extents.start[1];
	sphereStart[2] = tw->extents.start[2] + offsetZ;

	res = CM_TraceSphereThroughEdge( tw, sphereStart, edgeStart, edgeDir, trace );
	if ( res == SPHERE_MAY_HIT_V0 )
		CM_TraceSphereThroughVertex( tw, false, sphereStart, edgeStart, trace );
	else if ( res == SPHERE_MAY_HIT_V1 )
		CM_TraceSphereThroughVertex( tw, false, sphereStart, edgeEnd, trace );
}

/*
=============
CM_TraceCapsuleThroughBorder
=============
*/
static void CM_TraceCapsuleThroughBorder( const traceWork_t *tw, const CollisionBorder *border, trace_t *trace )
{
	float deltaDot;
	float radius;
	float startDist;
	float frac;
	float hitPos[3];
	float along;
	double endPos;
	float vert[3];
	float diff[2];
	float b;
	float distSq;
	float c;
	float disc;
	float zDiff;
	double sphereOffsetZ;

	deltaDot = Vec2Dot( tw->delta, border->distEq );
	if ( deltaDot >= 0.0f )
		return;

	radius = tw->radius + MESH_CLIP_EPSILON;
	startDist = Vec2Dot( tw->extents.start, border->distEq ) - border->distEq[2];
	frac = (radius - startDist) / deltaDot;
	if ( frac >= trace->fraction || tw->deltaLen * frac < -radius )
		return;

	Vec3Mad( tw->extents.start, frac, tw->delta, hitPos );

	along = hitPos[0] * border->distEq[1] - border->distEq[0] * hitPos[1] - border->start;
	if ( along < 0.0f )
	{
		vert[0] = border->start * border->distEq[1] + border->distEq[2] * border->distEq[0];
		vert[1] = border->distEq[2] * border->distEq[1] - border->start * border->distEq[0];
		Vec2Sub( tw->extents.start, vert, diff );
		b = tw->delta[0] * diff[0] + tw->delta[1] * diff[1];
		if ( b >= 0.0f )
			return;

		distSq = diff[1] * diff[1] + diff[0] * diff[0];
		c = distSq - radius * radius;
		if ( c < 0.0f )
		{
			float radiusSq;

			vert[2] = border->zBase;
			if ( I_fabs( vert[2] - tw->extents.start[2] ) > tw->offsetZ )
				return;

			Vec3Set( trace->normal, border->distEq[0], border->distEq[1], 0.0f );
			trace->walkable = false;
			trace->fraction = 0.0f;
			radiusSq = tw->radius * tw->radius;
			if ( distSq < radiusSq )
				trace->startsolid = true;
			return;
		}

		disc = b * b - c * tw->deltaLenSq;
		if ( disc < 0.0f )
			return;
		frac = (-b - I_sqrt( disc )) / tw->deltaLenSq;
		if ( frac >= trace->fraction || frac <= 0.0f )
			return;

		Vec3Mad( tw->extents.start, frac, tw->delta, hitPos );
		along = 0.0f;
	}
	else if ( along > border->length )
	{
		endPos = border->start;
		endPos += border->length;
		vert[0] = (float)(border->distEq[0] * border->distEq[2] + border->distEq[1] * endPos);
		vert[1] = (float)(border->distEq[1] * border->distEq[2] - endPos * border->distEq[0]);
		Vec2Sub( tw->extents.start, vert, diff );
		b = tw->delta[0] * diff[0] + tw->delta[1] * diff[1];
		if ( b >= 0.0f )
			return;

		distSq = diff[1] * diff[1] + diff[0] * diff[0];
		c = distSq - radius * radius;
		if ( c < 0.0f )
		{
			float radiusSq;

			vert[2] = border->zBase + border->zSlope * border->length;
			if ( I_fabs( tw->extents.start[2] - vert[2] ) > tw->offsetZ )
				return;

			Vec3Set( trace->normal, border->distEq[0], border->distEq[1], 0.0f );
			trace->walkable = false;
			trace->fraction = 0.0f;
			radiusSq = tw->radius * tw->radius;
			if ( distSq < radiusSq )
				trace->startsolid = true;
			return;
		}

		disc = b * b - c * tw->deltaLenSq;
		if ( disc < 0.0f )
			return;
		frac = (-b - I_sqrt( disc )) / tw->deltaLenSq;
		if ( frac >= trace->fraction || frac <= 0.0f )
			return;

		Vec3Mad( tw->extents.start, frac, tw->delta, hitPos );
		along = border->length;
	}
	else
	{
		if ( frac < 0.0f )
			frac = 0.0f;
	}

	zDiff = border->zBase + border->zSlope * along - hitPos[2];

	if ( zDiff > tw->offsetZ )
	{
		float maxZ = tw->offsetZ + tw->radius;
		if ( zDiff < maxZ )
			CM_TraceSphereThroughBorder( tw, border, tw->offsetZ, trace );
		return;
	}
	else
	{
		float negOffsetZ = -tw->offsetZ;
		if ( zDiff < negOffsetZ )
		{
			float minZ = negOffsetZ - tw->radius;
			if ( zDiff > minZ )
				CM_TraceSphereThroughBorder( tw, border, negOffsetZ, trace );
			return;
		}
		trace->walkable = false;
		trace->fraction = frac;
		Vec3Set( trace->normal, border->distEq[0], border->distEq[1], 0.0f );
	}
}

/*
=============
CM_TraceThroughAabbTree_work
=============
*/
static void CM_TraceThroughAabbTree_work( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	int partitionIndex;
	const CollisionPartition *partition;
	int checkStamp;
	int borderIndex;
	int triIndex;

	partitionIndex = aabbTree->u.partitionIndex;
	checkStamp = tw->threadInfo.checkcount.global;
	if ( Sys_InterlockedExchange( &tw->threadInfo.checkcount.partitions[partitionIndex], checkStamp ) == checkStamp )
		return;

	partition = &cm.partitions[partitionIndex];
	if ( tw->isPoint )
	{
		const unsigned short *indices = &cm.triIndices[3 * partition->firstTri];
		if ( tw->doublesided && !(cm.materials[aabbTree->materialIndex].contentFlags & CONTENTS_WATER) )
		{
			bool hit = false;
			for ( triIndex = 0; triIndex < partition->triCount; ++triIndex )
			{
				const float *v0 = cm.verts[indices[3 * triIndex + 0]];
				const float *v1 = cm.verts[indices[3 * triIndex + 1]];
				const float *v2 = cm.verts[indices[3 * triIndex + 2]];
				if ( collide_segment_triangle( tw->extents.start, tw->delta, v0, v1, v2, trace->fraction, &trace->fraction ) )
				{
					float e0[3];
					float e1[3];
					hit = true;
					Vec3Sub( v0, v1, e0 );
					Vec3Sub( v0, v2, e1 );
					Vec3Cross( e1, e0, trace->normal );
				}
			}
			if ( hit )
			{
				Vec3Normalize( trace->normal );
				if ( Vec3Dot( tw->delta, trace->normal ) > 0.0f )
				{
					trace->normal[0] = -trace->normal[0];
					trace->normal[1] = -trace->normal[1];
					trace->normal[2] = -trace->normal[2];
				}
			}
		}
		else
		{
			for ( triIndex = 0; triIndex < partition->triCount; ++triIndex )
				CM_TracePointThroughTriangle( tw, &indices[3 * triIndex], trace );
		}
	}
	else
	{
		const unsigned short *indices = &cm.triIndices[3 * partition->firstTri];
		for ( triIndex = 0; triIndex < partition->triCount; ++triIndex )
			CM_TraceCapsuleThroughTriangle( tw, triIndex, &indices[3 * triIndex], trace );

		if ( (tw->delta[0] != 0.0f || tw->delta[1] != 0.0f) && tw->offsetZ != 0.0f && partition->borderCount )
		{
			const CollisionBorder *border = partition->borders;
			for ( borderIndex = 0; borderIndex < partition->borderCount; ++borderIndex, ++border )
				CM_TraceCapsuleThroughBorder( tw, border, trace );
		}
	}
}

/*
=============
CM_TraceThroughAabbTree_r
=============
*/
static void CM_TraceThroughAabbTree_r( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	const CollisionAabbTree *stack[128];
	unsigned int sp;

	if ( CM_CullBox( tw, aabbTree->origin, aabbTree->halfSize ) )
		return;

	stack[0] = aabbTree;
	sp = 1;
	while ( sp )
	{
		const CollisionAabbTree *child;
		const CollisionAabbTree *now = stack[--sp];
		if ( now->childCount )
		{
			const CollisionAabbTree *localTree = &cm.aabbTrees[now->u.firstChildIndex];
			child = localTree + now->childCount;
			do
			{
				--child;
				if ( !CM_CullBox( tw, child->origin, child->halfSize ) )
					stack[sp++] = child;
			}
			while ( child != localTree );
		}
		else
		{
			CM_TraceThroughAabbTree_work( tw, now, trace );
		}
	}
}

/*
=============
CM_TraceThroughPartition
=============
*/
void CM_TraceThroughPartition( const traceWork_t *tw, int partitionIndex, trace_t *trace )
{
	int checkStamp;
	const CollisionPartition *partition;
	int triIndex;
	int borderIndex;

	checkStamp = tw->threadInfo.checkcount.global;
	if ( Sys_InterlockedExchange( &tw->threadInfo.checkcount.partitions[partitionIndex], checkStamp ) == checkStamp )
		return;

	partition = &cm.partitions[partitionIndex];
	{
		const unsigned short *indices = &cm.triIndices[3 * partition->firstTri];
		if ( tw->isPoint )
		{
			if ( tw->doublesided )
			{
				bool hit = false;
				for ( triIndex = partition->firstTri; triIndex < partition->firstTri + partition->triCount; ++triIndex )
				{
					const float *v0 = cm.verts[indices[3 * triIndex + 0]];
					const float *v1 = cm.verts[indices[3 * triIndex + 1]];
					const float *v2 = cm.verts[indices[3 * triIndex + 2]];
					if ( collide_segment_triangle( tw->extents.start, tw->delta, v0, v1, v2, trace->fraction, &trace->fraction ) )
					{
						float e0[3];
						float e1[3];
						hit = true;
						Vec3Sub( v0, v1, e0 );
						Vec3Sub( v0, v2, e1 );
						Vec3Cross( e1, e0, trace->normal );
					}
				}
				if ( hit )
				{
					Vec3Normalize( trace->normal );
					if ( Vec3Dot( tw->delta, trace->normal ) > 0.0f )
					{
						trace->normal[0] = -trace->normal[0];
						trace->normal[1] = -trace->normal[1];
						trace->normal[2] = -trace->normal[2];
					}
				}
			}
			else
			{
				for ( triIndex = partition->firstTri; triIndex < partition->firstTri + partition->triCount; ++triIndex )
					CM_TracePointThroughTriangle( tw, &cm.triIndices[3 * triIndex], trace );
			}
		}
		else
		{
			for ( triIndex = partition->firstTri; triIndex < partition->firstTri + partition->triCount; ++triIndex )
				CM_TraceCapsuleThroughTriangle( tw, triIndex, &cm.triIndices[3 * triIndex], trace );

			if ( (tw->delta[0] != 0.0f || tw->delta[1] != 0.0f) && tw->offsetZ != 0.0f )
			{
				for ( borderIndex = 0; borderIndex < partition->borderCount; ++borderIndex )
					CM_TraceCapsuleThroughBorder( tw, &partition->borders[borderIndex], trace );
			}
		}
	}
}

/*
=============
CM_PositionTestInAabbTree_r
=============
*/
static void CM_PositionTestInAabbTree_r( const traceWork_t *tw, CollisionAabbTree *aabbTree, trace_t *trace )
{
	int i;

	if ( CM_CullBox( tw, aabbTree->origin, aabbTree->halfSize ) )
		return;

	if ( aabbTree->childCount )
	{
		CollisionAabbTree *child = &cm.aabbTrees[aabbTree->u.firstChildIndex];
		for ( i = 0; i < aabbTree->childCount; ++i, ++child )
		{
			CM_PositionTestInAabbTree_r( tw, child, trace );
			if ( trace->startsolid )
				break;
		}
	}
	else
	{
		int partitionIndex = aabbTree->u.partitionIndex;
		int checkcount = (short)tw->threadInfo.checkcount.global;
		if ( Sys_InterlockedExchange( &tw->threadInfo.checkcount.partitions[partitionIndex], checkcount ) == checkcount )
			return;
		{
			const CollisionPartition *partition = &cm.partitions[partitionIndex];
			const unsigned short *indices = &cm.triIndices[3 * partition->firstTri];
			int triCount = partition->triCount;
			if ( triCount )
			{
				do
				{
					CM_PositionTestCapsuleInTriangle( tw, indices, trace );
					if ( trace->startsolid )
						break;
					indices += 3;
					--triCount;
				}
				while ( triCount );
			}
		}
	}
}

/*
=============
CM_TraceThroughAabbTree
=============
*/
void CM_TraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	const dmaterial_t *material;
	float oldFrac;

	material = &cm.materials[aabbTree->materialIndex];
	if ( !(tw->contents & material->contentFlags) )
		return;

	oldFrac = trace->fraction;
	CM_TraceThroughAabbTree_r( tw, aabbTree, trace );
	if ( trace->fraction < oldFrac )
	{
		trace->surfaceFlags = material->surfaceFlags;
		trace->contents = material->contentFlags;
		trace->material = material->material;
	}
}

/*
=============
CM_SightTraceThroughAabbTree
=============
*/
void CM_SightTraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	CM_TraceThroughAabbTree( tw, aabbTree, trace );
}

/*
=============
CM_MeshTestInLeaf
=============
*/
void CM_MeshTestInLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace )
{
	int i;
	CollisionAabbTree *aabbTree;
	const dmaterial_t *material;

	for ( i = 0; i < leaf->collAabbCount; ++i )
	{
		aabbTree = &cm.aabbTrees[leaf->firstCollAabbIndex + i];
		material = &cm.materials[aabbTree->materialIndex];
		if ( !(material->contentFlags & tw->contents) )
			continue;

		CM_PositionTestInAabbTree_r( tw, aabbTree, trace );
		if ( trace->allsolid )
		{
			trace->surfaceFlags = material->surfaceFlags;
			trace->contents = material->contentFlags;
			trace->material = material->material;
			return;
		}
	}
}

/*
=============
CM_MeshTestGeomInLeaf
=============
*/
void CM_MeshTestGeomInLeaf( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace )
{
	const dmaterial_t *material;
	int partitionIndex;
	int checkcount;
	const CollisionPartition *partition;
	const unsigned short *indices;
	int triCount;

	material = &cm.materials[aabbTree->materialIndex];
	if ( !(tw->contents & material->contentFlags) )
		return;

	partitionIndex = aabbTree->u.partitionIndex;
	partition = &cm.partitions[partitionIndex];
	checkcount = (short)tw->threadInfo.checkcount.global;
	if ( Sys_InterlockedExchange( &tw->threadInfo.checkcount.partitions[partitionIndex], checkcount ) == checkcount )
		return;

	indices = &cm.triIndices[3 * partition->firstTri];
	triCount = partition->triCount;
	if ( triCount )
	{
		do
		{
			CM_PositionTestCapsuleInTriangle( tw, indices, trace );
			if ( trace->startsolid )
				break;
			indices += 3;
			--triCount;
		}
		while ( triCount );
	}
	if ( trace->allsolid )
	{
		trace->surfaceFlags = material->surfaceFlags;
		trace->contents = material->contentFlags;
		trace->material = material->material;
	}
}

/*
=============
CM_GetAabbTreeTriangleCount
=============
*/
// Dead-code reconstruction (not original source)
int CM_GetAabbTreeTriangleCount( const CollisionAabbTree *tree )
{
	if ( !tree || tree->childCount != 0 || !cm.partitions )
		return 0;
	if ( tree->u.partitionIndex >= cm.partitionCount )
		return 0;
	return (int)cm.partitions[tree->u.partitionIndex].triCount;
}
