/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef FX_CURVE_H
#define FX_CURVE_H

struct FxCurve
{
	int dimensionCount;
	int keyCount;
	float keys[1];
};

struct FxCurveIterator
{
	const FxCurve *master;
	int currentKeyIndex;
};

void FxCurveIterator_Create( FxCurveIterator *createe, const FxCurve *master );
void FxCurveIterator_Release( FxCurveIterator *releasee );
const FxCurve *FxCurve_AllocAndCreateWithKeys( const float *keyArray, int dimensionCount, int keyCount );

inline float FxCurve_Interpolate1d( const float *key, float intermediateTime )
{
	float time0 = key[0];
	float time1 = key[2];
	float value0 = key[1];
	float value1 = key[3];

	return (intermediateTime - time0) * (value1 - value0) / (time1 - time0) + value0;
}

inline void FxCurve_Interpolate3d( const float *key, float intermediateTime, float *result )
{
	float time0 = key[0];
	float time1 = key[4];
	float lerp;

	lerp = (intermediateTime - time0) / (time1 - time0);
	result[0] = (key[5] - key[1]) * lerp + key[1];
	result[1] = (key[6] - key[2]) * lerp + key[2];
	result[2] = (key[7] - key[3]) * lerp + key[3];
}

inline void FxCurveIterator_MoveToTime( FxCurveIterator *source, float time )
{
	const FxCurve *master;
	int keySize;
	const float *key;

	master = source->master;
	keySize = master->dimensionCount + 1;
	key = &master->keys[source->currentKeyIndex * keySize];
	if ( time < key[0] )
	{
		source->currentKeyIndex = 0;
		key = master->keys;
	}
	while ( key[keySize] < time )
	{
		++source->currentKeyIndex;
		key += keySize;
	}
}

inline float FxCurveIterator_SampleTimeVec1( FxCurveIterator *source, float time )
{
	const float *key;
	float value;

	FxCurveIterator_MoveToTime( source, time );
	key = &source->master->keys[2 * source->currentKeyIndex];
	value = FxCurve_Interpolate1d( key, time );
	return value;
}

inline void FxCurveIterator_SampleTimeVec3( FxCurveIterator *source, float *replyVector, float time )
{
	FxCurveIterator_MoveToTime( source, time );
	FxCurve_Interpolate3d( &source->master->keys[source->currentKeyIndex * 4], time, replyVector );
}

#endif
