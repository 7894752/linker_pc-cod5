/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef TRACE_H
#define TRACE_H

#include "../universal/com_pack_types.h"

typedef float vec3_t[3];
struct LitTriangle;

enum TraceHitGeoType
{
	TRACE_HIT_WORLD_GEO,
	TRACE_HIT_MODEL_GEO
};

union TraceHitGeo
{
	const LitTriangle *world;
	bool modelFlipped;
};

struct TraceHit
{
	TraceHitGeoType geoType;
	TraceHitGeo geometry;
	float barycentric[2], fraction;
	unsigned int sampleMask;
};

struct TraceOutput
{
	float fraction;
	unsigned int uniqueHitCount;
	TraceHit hits[31];
};

class hybrid_vector
{
	float vec[4];

public:
	inline operator const vec3_t &() const
	{
		return *(const vec3_t *)vec;
	}

	inline operator vec3_t &()
	{
		return *(vec3_t *)vec;
	}

	inline float operator[](int index) const
	{
		return vec[index];
	}

	inline float &operator[](int index)
	{
		return vec[index];
	}
};

struct TraceExtents
{
	hybrid_vector start, end, invDelta;
};

void CM_CalcTraceExtents(TraceExtents *extents);
int CM_TraceBox(const TraceExtents *extents, const float mins[3], const float maxs[3], float fraction);
bool CM_TraceSphere(const TraceExtents *extents, const float origin[3], float radius, float fraction);

struct TraceInput : TraceExtents
{
	vec3_t delta;
	bool supersampleAlpha;
	vec3_t sampleCross0, sampleCross1;
};

struct TraceWork
{
	TraceInput input;
	TraceOutput out;
};

void TraceSetup(const float start[3], const float end[3], const float tangent[3], const float binormal[3], TraceWork *work);
void TraceWorld(TraceWork *trace);
float GetTraceVisibility(const TraceOutput *output);

#endif
