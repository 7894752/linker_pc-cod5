/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef COM_PACK_TYPES_H
#define COM_PACK_TYPES_H

union PackedUnitVec
{
	unsigned int packed;
	unsigned char array[4];
};

union PackedTexCoords
{
	unsigned int packed;
	unsigned short array[2];
};

#endif
