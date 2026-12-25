/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <new>
#include <ctype.h>
#include <float.h>
#include <math.h>
#include <string.h>
#include "universal/com_math.h"
#include "universal/com_vector.h"

struct SndSpeakerEntry
{
	unsigned int channelMask;
	float angleRad;
};

struct SndSpeakerConfig
{
	const char *name;
	unsigned int speakerMask;
	int channelCount;
	int maxChannels;
	int speakerCount;
	SndSpeakerEntry speakers[8];
};

SndSpeakerConfig snd_speaker_configs[4] =
{
	{
		"Stereo", 0x03, 2, 2, 2,
		{
			{ 1, 5.49778748f },
			{ 2, 0.785398185f },
		}
	},
	{
		"5.1", 0x3F, 6, 6, 5,
		{
			{ 1, 5.49778748f },
			{ 4, 0.0f },
			{ 2, 0.785398185f },
			{ 32, 2.0420351f },
			{ 16, 3.92699099f },
		}
	},
	{
		"5.1 No Center 3D", 0x3F, 6, 6, 4,
		{
			{ 1, 5.49778748f },
			{ 2, 0.785398185f },
			{ 32, 2.0420351f },
			{ 16, 3.92699099f },
		}
	},
	{
		"7.1", 0xFF, 8, 6, 7,
		{
			{ 1, 5.49778748f },
			{ 4, 0.0f },
			{ 2, 0.785398185f },
			{ 32, 1.91986215f },
			{ 128, 2.0420351f },
			{ 64, 3.92699099f },
			{ 16, 4.36332321f },
		}
	}
};

/*
=============
Snd_NormalizeAngle
=============
*/
// Dead-code reconstruction (not original source)
float Snd_NormalizeAngle( float angle )
{
	while ( angle < 0.0f )
		angle = (float)(angle + (double)6.2831854820251465);
	while ( angle >= (double)6.2831854820251465 )
		angle = (float)(angle - (double)6.2831854820251465);
	return angle;
}

/*
=============
SND_DirToAngle
=============
*/
// Dead-code reconstruction (not original source)
float SND_DirToAngle( float dy, float dx )
{
	return (float)atan2( (double)dy, (double)dx );
}

/*
=============
SND_ConeAttenuation
=============
*/
// Dead-code reconstruction (not original source)
float SND_ConeAttenuation( float angleRad )
{
	return (float)cos( (double)angleRad );
}

/*
=============
SND_LinearTodB
=============
*/
// Dead-code reconstruction (not original source)
float SND_LinearTodB( float linear )
{
	if ( linear <= 0.0f )
		return -100.0f;
	return 20.0f * (float)log10( (double)linear );
}

/*
=============
SND_Pow10Scale
=============
*/
// Dead-code reconstruction (not original source)
float SND_Pow10Scale( double exponent )
{
	return (float)pow( 10.0, exponent );
}

/*
=============
SND_GetNearestPointOnSegment
=============
*/
// Dead-code reconstruction (not original source)
void SND_GetNearestPointOnSegment( const vec3_t P, const vec3_t A, const vec3_t B, vec3_t nearPoint )
{
	vec3_t ab;
	vec3_t ap;
	float abLenSq;
	float dot;
	float t;

	Vec3Sub( B, A, ab );
	Vec3Sub( P, A, ap );
	abLenSq = Vec3LengthSq( ab );
	if ( abLenSq <= 0.0f )
	{
		Vec3Copy( A, nearPoint );
		return;
	}
	dot = ap[0] * ab[0] + ap[1] * ab[1] + ap[2] * ab[2];
	t = I_fmax( 0.0f, I_fmin( 1.0f, dot / abLenSq ) );
	Vec3Mad( A, t, ab, nearPoint );
}

/*
=============
SND_GetNearestPointOnStrip
=============
*/
// Dead-code reconstruction (not original source)
void SND_GetNearestPointOnStrip( const vec3_t P, const vec3_t *points, unsigned int count, vec3_t nearPoint )
{
	float bestDistSq;
	vec3_t candidate;
	vec3_t diff;
	unsigned int i;

	bestDistSq = FLT_MAX;
	for ( i = 0; i + 1 < count; i++ )
	{
		float d;
		SND_GetNearestPointOnSegment( P, points[i], points[i + 1], candidate );
		Vec3Sub( P, candidate, diff );
		d = Vec3LengthSq( diff );
		if ( d < bestDistSq )
		{
			bestDistSq = d;
			Vec3Copy( candidate, nearPoint );
		}
	}
}

/*
=============
SND_WrapHalfTurn
=============
*/
// Dead-code reconstruction (not original source)
float SND_WrapHalfTurn( float angle )
{
	if ( angle > (double)3.1415927410125732 )
		angle = (float)(angle - (double)3.1415927410125732);
	return angle;
}

/*
=============
SND_ScaleUnsignedSteps
=============
*/
// Dead-code reconstruction (not original source)
float SND_ScaleUnsignedSteps( unsigned int scaleSteps )
{
	return (float)scaleSteps;
}

/*
=============
SND_PercentToFraction
=============
*/
// Dead-code reconstruction (not original source)
double SND_PercentToFraction( double pct )
{
	return pct / 100.0;
}

/*
=============
SND_dBToLinear
=============
*/
// Dead-code reconstruction (not original source)
float SND_dBToLinear( float dB, unsigned int scaleSteps )
{
	double scaled = (double)dB * (double)0.1f;
	double pct = SND_PercentToFraction( scaled );
	return SND_Pow10Scale( pct ) * SND_ScaleUnsignedSteps( scaleSteps );
}

/*
=============
SND_AngleToSin
=============
*/
// Dead-code reconstruction (not original source)
float SND_AngleToSin( float angleRad )
{
	return (float)sin( (double)angleRad );
}

#define SND_HASH_SEED 5381
#define SND_HASH_MULT 65599

/*
=============
SND_HashName
=============
*/
unsigned int SND_HashName( const char *name )
{
	unsigned int len;
	unsigned int hash;
	unsigned int i;

	len = strlen( name );
	hash = SND_HASH_SEED;
	for ( i = 0; i < len; i++ )
		hash = SND_HASH_MULT * hash + tolower( name[i] );

	if ( !hash )
		return 1;
	return hash;
}
