/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef DB_LINKER_H
#define DB_LINKER_H

#include "db_file.h"

struct XAsset;

int DB_AddExternalDataSize( int size );
void DB_BeginSaveXAssets( XAsset *assets, int assetCount );
void DB_EndSaveXAssets( XBlock *blocks );
void DB_WriteFastFile( const XBlock *blocks, const char *basePath, const char *zoneName, bool isSigned );

#endif
