/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef COM_MATH_INLINES_H
#define COM_MATH_INLINES_H

#include <math.h>

extern const float vec3_origin[3];

__inline int IS_NAN( float x )
{
	union
	{
		float fValue;
		int iValue;
	} u;

	u.fValue = x;
	return (u.iValue & 0x7f800000) == 0x7f800000;
}

inline void Vec3Lerp( const float from[3], const float to[3], float fraction, float out[3] )
{
	out[0] = from[0] + (to[0] - from[0]) * fraction;
	out[1] = from[1] + (to[1] - from[1]) * fraction;
	out[2] = from[2] + (to[2] - from[2]) * fraction;
}

inline float RadFloatFloor( float value )
{
	return floorf( value );
}

inline float I_fsel( float comparand, float valGE, float valLT )
{
	return comparand >= 0.0f ? valGE : valLT;
}

inline float I_fmin( float a, float b )
{
	float delta = b - a;
	return I_fsel( delta, a, b );
}

inline float I_fmax( float left, float right )
{
	const float delta = left - right;
	if ( delta >= 0.0f )
		return left;
	return right;
}

inline float I_fclamp( float value, float minimum, float maximum )
{
	float upperDifference = value - maximum;
	float upperClamped = upperDifference >= 0.0f ? maximum : value;
	float lowerDifference = minimum - value;
	return lowerDifference >= 0.0f ? minimum : upperClamped;
}

inline void Vec3Copy( const float source[3], float dest[3] )
{
	dest[0] = source[0];
	dest[1] = source[1];
	dest[2] = source[2];
}

inline void Vec3Sub( const float left[3], const float right[3], float difference[3] )
{
	difference[0] = left[0] - right[0];
	difference[1] = left[1] - right[1];
	difference[2] = left[2] - right[2];
}

inline void Vec3Mad( const float start[3], float scale, const float dir[3], float out[3] )
{
	out[0] = start[0] + scale * dir[0];
	out[1] = start[1] + scale * dir[1];
	out[2] = start[2] + scale * dir[2];
}

inline float Vec3LengthSq( const float value[3] )
{
	return value[0] * value[0] + value[1] * value[1] + value[2] * value[2];
}

inline float Vec3Dot( const float a[3], const float b[3] )
{
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

inline void Vec3Cross( const float v0[3], const float v1[3], float cross[3] )
{
	cross[0] = v0[1] * v1[2] - v0[2] * v1[1];
	cross[1] = v0[2] * v1[0] - v0[0] * v1[2];
	cross[2] = v0[0] * v1[1] - v0[1] * v1[0];
}

#endif
