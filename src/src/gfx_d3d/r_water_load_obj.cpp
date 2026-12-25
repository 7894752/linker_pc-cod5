/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <math.h>
#include <string.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "r_image.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define MIN_WATER_SIZE 4
#define MAX_WATER_SIZE 64
#define WATER_MAX_TEXTURES 16

#include "r_material.h"

void *Material_Alloc( int size );
void R_FreeWaterMemory( void *ptr );
GfxImage *Image_AllocWaterImage( const char *name, unsigned short width, unsigned short height );
void GaussianRandom( float *f0, float *f1 );

static int waterCount;
static water_t waterArray[WATER_MAX_TEXTURES];
int marker_r_water_load_obj;

static inline bool IsPowerOf2( int x )
{
	return (x & (x - 1)) == 0;
}

/*
=============
Vec2Dot_Water
=============
*/
float Vec2Dot_Water( const float *vec0, const float *vec1 )
{
	return vec0[1] * vec1[1] + vec0[0] * vec1[0];
}

/*
=============
Vec2LengthSq_Water
=============
*/
float Vec2LengthSq_Water( const float *v )
{
	return v[1] * v[1] + v[0] * v[0];
}

/*
=============
R_WaterMatches
=============
*/
static int R_WaterMatches( const water_t *w0, const water_t *w1 )
{
	assert( w0 );
	assert( w1 );
	if ( w0->M != w1->M )
		return 0;
	if ( w0->N != w1->N )
		return 0;
	if ( w0->Lx != w1->Lx )
		return 0;
	if ( w0->Lz != w1->Lz )
		return 0;
	if ( I_fabs( w0->amplitude - w1->amplitude ) > 0.001f )
		return 0;
	if ( I_fabs( w0->gravity - w1->gravity ) > 0.1 )
		return 0;
	if ( I_fabs( w0->windvel - w1->windvel ) > 0.1 )
		return 0;
	float dot = Vec2Dot_Water( w0->winddir, w1->winddir );
	float denom = (float)(I_sqrt( Vec2LengthSq_Water( w0->winddir ) * Vec2LengthSq_Water( w1->winddir ) ) + 1.0e-10);
	float cosAngle = dot / denom;
	if ( I_fabs( cosAngle - 1.0f ) > 0.001f )
		return 0;
	return 1;
}

/*
=============
R_GenerateWaterInitialData
=============
*/
static void R_GenerateWaterInitialData( water_t *water )
{
	assert( water );
	float L = water->windvel * water->windvel;
	float L2 = L * L / water->gravity;
	float kxScale = (2.0f * (float)M_PI) / (water->Lx * water->N);
	float kzScale = (2.0f * (float)M_PI) / (water->Lz * water->M);
	int index = 0;

	for ( int n = -(water->N / 2); n < water->N / 2; ++n )
	{
		float kx = n * kxScale;
		for ( int m = -(water->M / 2); m < water->M / 2; ++m )
		{
			float kz = m * kzScale;
			float xi[2];
			float w2;
			GaussianRandom( &xi[0], &xi[1] );
			float kLenSq = kz * kz + kx * kx;
			float kLen = I_sqrt( kLenSq );
			w2 = kLen * water->gravity;
			float kDotW = water->winddir[0] * kx + water->winddir[1] * kz;
			if ( kDotW <= 0.0f )
			{
				water->H0[index].real = 0.0f;
				water->H0[index].imag = 0.0f;
				water->wTerm[index] = 0.0f;
			}
			else
			{
				float phillips = (float)exp( -1.0f / (kLenSq * L2) ) * water->amplitude / (kLenSq * kLenSq * kLenSq) * (kDotW * kDotW);
				float h0Scale = I_sqrt( phillips * 0.5f ) * water->amplitude;
				water->H0[index].real = xi[0] * h0Scale;
				water->H0[index].imag = xi[1] * h0Scale;
				water->wTerm[index] = I_sqrt( w2 );
			}
			++index;
		}
	}
}

/*
=============
R_InitWaterSetup
=============
*/
static void R_InitWaterSetup( const water_t *source, int waterIndex, water_t *destination )
{
	assert( source );
	assert( destination );
	int count = source->N * source->M;
	*destination = *source;
	destination->H0 = (complex_s *)Material_Alloc( count * sizeof( complex_s ) );
	destination->wTerm = (float *)Material_Alloc( count * sizeof( float ) );
	R_GenerateWaterInitialData( destination );
	GfxImage *image = Image_AllocWaterImage( va( "watersetup%i", waterIndex ), (unsigned short)source->M, (unsigned short)source->N );
	sanityCheck( image );
	destination->image = image;
}

/*
=============
R_LoadWaterSetup
=============
*/
water_t *R_LoadWaterSetup( const water_t *water )
{
	assert( IsPowerOf2( water->N ) );
	assert( IsPowerOf2( water->M ) );
	assertRange( water->M, MIN_WATER_SIZE, MAX_WATER_SIZE );
	assertRange( water->N, MIN_WATER_SIZE, MAX_WATER_SIZE );
	assert( water->Lx > 0 );
	assert( water->Lz > 0 );
	assert( water->gravity > 0 );
	assert( water->windvel > 0 );
	assert( water->winddir[0] || water->winddir[1] );
	assert( water->amplitude > 0 );

	int i;
	for ( i = 0; i < waterCount; ++i )
	{
		if ( R_WaterMatches( &waterArray[i], water ) )
			return &waterArray[i];
	}
	if ( i == WATER_MAX_TEXTURES )
	{
		Com_PrintError( CON_CHANNEL_GFX, "ERROR: map uses more than %i waterMap textures\n", WATER_MAX_TEXTURES );
		return NULL;
	}
	R_InitWaterSetup( water, i, &waterArray[i] );
	++waterCount;
	return &waterArray[i];
}

/*
=============
R_ShutdownWater
=============
*/
void R_ShutdownWater( void )
{
	while ( waterCount )
	{
		--waterCount;
		R_FreeWaterMemory( waterArray[waterCount].wTerm );
		R_FreeWaterMemory( waterArray[waterCount].H0 );
	}
}
