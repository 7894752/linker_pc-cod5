/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef R_LIGHT_H
#define R_LIGHT_H

#include "../database/db_assettypes.h"
#include "../database/db_assetheader.h"

struct GfxLightLoadConfig
{
	unsigned char *dest;
	unsigned int zoom;
};

GfxLightDef *R_LoadLightDef( const char *name );
void R_ResetLightDefLookup( void );
void R_FillLightDefLookup( XAssetHeader header, void *data );

#endif
