/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef CM_LOCAL_H
#define CM_LOCAL_H

#include "cm_clipmap.h"
#include "../universal/com_vector.h"

struct PhysGeomList;

class hybrid_vector
{
	float4 vec;

public:
	inline hybrid_vector()
	{
		vec.v[0] = 0.0f;
		vec.v[1] = 0.0f;
		vec.v[2] = 0.0f;
		vec.v[3] = 0.0f;
	}

	inline hybrid_vector( const float *v )
	{
		vec.v[0] = v[0];
		vec.v[1] = v[1];
		vec.v[2] = v[2];
		vec.v[3] = 0.0f;
	}

	inline hybrid_vector( const float4 v )
	{
		vec = v;
	}

	inline hybrid_vector( bool )
	{
	}

	inline operator float4() const
	{
		return vec;
	}

	inline operator const vec3_t &() const
	{
		return *(const vec3_t *)vec.v;
	}

	inline operator vec3_t &()
	{
		return *(vec3_t *)vec.v;
	}

	inline const float &operator[]( int index ) const
	{
		return vec.v[index];
	}

	inline float &operator[]( int index )
	{
		return vec.v[index];
	}
};

struct TraceExtents
{
	hybrid_vector start;
	hybrid_vector end;
	hybrid_vector invDelta;
};

#include "cm_trace_types.h"

struct traceWork_t
{
	hybrid_vector delta;
	hybrid_vector midpoint;
	hybrid_vector halfDelta;
	hybrid_vector halfDeltaAbs;
	hybrid_vector size;
	hybrid_vector bounds[2];
	hybrid_vector radiusOffset;
	TraceExtents extents;
	float deltaLen;
	float deltaLenSq;
	int contents;
	bool isPoint;
	bool axialCullOnly;
	bool doublesided;
	float radius;
	float offsetZ;
	float boundingRadius;
	TraceThreadInfo threadInfo;
};

enum TraceHitType
{
	TRACE_HITTYPE_NONE = 0,
	TRACE_HITTYPE_ENTITY = 1,
	TRACE_HITTYPE_DYNENT_MODEL = 2,
	TRACE_HITTYPE_DYNENT_BRUSH = 3,
};

struct trace_t
{
	hybrid_vector normal;
	float fraction;
	int surfaceFlags;
	int contents;
	const char *material;
	TraceHitType hitType;
	unsigned short hitId;
	unsigned short modelIndex;
	unsigned short partName;
	unsigned short boneIndex;
	unsigned short partGroup;
	bool allsolid;
	bool startsolid;
	bool walkable;
};

struct col_prim_t
{
	int type;
	union
	{
		const CollisionAabbTree *tree;
		const cbrush_t *brush;
	};
};

void CM_TracePointThroughTriangle( const traceWork_t *tw, const unsigned short *indices, trace_t *trace );
void CM_TraceThroughPartition( const traceWork_t *tw, int partitionIndex, trace_t *trace );
void CM_TraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace );
void CM_SightTraceThroughAabbTree( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace );
void CM_MeshTestInLeaf( const traceWork_t *tw, cLeaf_t *leaf, trace_t *trace );
void CM_MeshTest( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace );
void CM_MeshTestGeomInLeaf( const traceWork_t *tw, const CollisionAabbTree *aabbTree, trace_t *trace );

#endif
