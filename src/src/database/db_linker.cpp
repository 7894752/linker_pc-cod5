/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <windows.h>
#include <direct.h>
#include "../universal/q_shared.h"
#include "db_stream.h"
#include "db_linker.h"

#include "db_assetlist.h"

extern XAssetList *varXAssetList;
extern XAssetList *streamXAssetList;

void DB_InitBlocks( XBlock *blocks );
void DB_SetBlockSizes( void );
void DB_InitStreamOut( void );
void DB_ShutdownStreamOut( void );
void Save_DelayStream( void );
void DB_InitStreamMap( void );
void DB_ShutdownStreamMap( void );
unsigned char *DB_GetStreamOut( void );
int DB_GetStreamOutSize( void );
void DB_InitTempStreamSave( void );
void DB_ShutdownTempStreamSave( void );
void DB_InitStringTable( void );
void DB_ShutdownStringTable( void );
void DB_SortStringTable( void );
void DB_SaveXFile( const char *filename, const XBlock *blocks, const unsigned char *buf, int size, int externalSize, bool isSigned );
void DB_FreeXZoneMemory( XBlock *blocks );
XAssetList *AllocSave_XAssetList( void );
void Save_XAssetList( bool atStreamStart );
void Mark_XAssetList( bool atStreamStart );
int SEH_GetCurrentLanguage( void );
const char *SEH_GetLanguageName( int language );

#define DB_MAX_OSPATH 256

static int s_externalDataSize;

/*
=============
DB_AddExternalDataSize
=============
*/
int DB_AddExternalDataSize( int size )
{
	s_externalDataSize += size;
	return size;
}

/*
=============
DB_EndSaveXAssets
=============
*/
void DB_EndSaveXAssets( XBlock *blocks )
{
	DB_InitBlocks( blocks );
	DB_InitTempStreamSave();
	DB_InitStreamMap();
	DB_InitStreamOut();
	DB_InitStreams( blocks );
	streamXAssetList = AllocSave_XAssetList();
	Save_XAssetList( true );
	Save_DelayStream();
	DB_ShutdownStreamMap();
	DB_ShutdownTempStreamSave();
	DB_SetBlockSizes();
	DB_FreeXZoneMemory( blocks );
	DB_ShutdownStringTable();
	VirtualFree( varXAssetList->stringList.strings, 0, MEM_RELEASE );
	VirtualFree( varXAssetList, 0, MEM_RELEASE );
}

/*
=============
DB_WriteFastFile
=============
*/
void DB_WriteFastFile( const XBlock *blocks, const char *basePath, const char *zoneName, bool isSigned )
{
	char path[DB_MAX_OSPATH];

	Com_Printf( CON_CHANNEL_FILES, "Saving '%s'...", zoneName );
	Com_sprintf( path, sizeof( path ), "%s\\zone", basePath );
	_mkdir( path );
	Com_sprintf( path, sizeof( path ), "%s\\zone\\%s\\%s.ff", basePath, SEH_GetLanguageName( SEH_GetCurrentLanguage() ), zoneName );
	DB_SaveXFile( path, blocks, DB_GetStreamOut(), DB_GetStreamOutSize(), s_externalDataSize, isSigned );
	DB_ShutdownStreamOut();
	s_externalDataSize = 0;
	Com_Printf( CON_CHANNEL_FILES, "done.\n" );
}

/*
=============
DB_BeginSaveXAssets
=============
*/
void DB_BeginSaveXAssets( XAsset *assets, int assetCount )
{
	varXAssetList = (XAssetList *)VirtualAlloc( NULL, sizeof( XAssetList ), MEM_COMMIT, PAGE_READWRITE );
	varXAssetList->assets = assets;
	varXAssetList->assetCount = assetCount;
	DB_InitStringTable();
	DB_InitStreamMap();
	Mark_XAssetList( true );
	DB_ShutdownStreamMap();
	DB_SortStringTable();
}
