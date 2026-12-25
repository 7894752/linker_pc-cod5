/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef COM_PACK_H
#define COM_PACK_H

#include "com_pack_types.h"

typedef unsigned char byte;

union FloatBits
{
	float f;
	int i;
	unsigned u;
	byte b[4];
};

PackedUnitVec Vec3PackUnitVec(const float unitVec[3]);
void Vec3UnpackUnitVec(PackedUnitVec packed, float out[3]);
PackedTexCoords Vec2PackTexCoords(const float v[2]);
void Vec2UnpackTexCoords(PackedTexCoords, float out[2]);
void Vec3PackNormAxis( const float axis[3][3], float result[3][3] );

#endif
