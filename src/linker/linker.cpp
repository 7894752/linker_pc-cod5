/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#define _CRT_SECURE_NO_DEPRECATE
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <math.h>
#include <direct.h>
#include <io.h>
#include <conio.h>

#include <string>
#include <vector>
#include <set>
#include <map>
#include <utility>

#include "linker.h"
#include "src/universal/dvar.h"
#include "src/universal/com_files.h"
#include "src/database/db_assettypes.h"
#include "src/database/db_linker.h"
#include "src/game/g_load_utils.h"
#include "src/stringed/stringed_public.h"

#define MAX_ASSET_COUNT 0x10000
#define STUB_ASSET_PREFIX ','

enum
{
	ASSET_TYPE_CSV_INCLUDE = 35,
	ASSET_TYPE_CSV_IGNORE = 36,
};

enum IgnoreType
{
	IGNORE_NO = 0,
	IGNORE_INCLUDE = 1,
	IGNORE_FULL = 2,
};

enum ConsoleColor
{
	CON_COLOR_DEFAULT = 0,
	CON_COLOR_RED = 1,
	CON_COLOR_GREEN = 2,
	CON_COLOR_YELLOW = 3,
	CON_COLOR_BLUE = 4,
	CON_COLOR_CYAN = 5,
	CON_COLOR_MAGENTA = 6,
};

enum
{
	LINKER_MAX_FILE_LIST = 16,
	LINKER_FASTFILE_VERSION = 387,
};


struct SndCurveLoadedFile
{
	unsigned char data[0x180];
};

#include "../src/gfx_d3d/r_material_usage.h"

struct MenuSource
{
	char filename[MAX_QPATH];
	int lineNum;
};

struct AssetFileEntry
{
	XAssetType type;
	char name[MAX_QPATH];
	std::string loadSpec;
	std::string loadSpecCurGame;
};

// Dead-code reconstruction (not original source)
struct AuxAssetRecord
{
	unsigned char data[112];
	bool operator<( const AuxAssetRecord &other ) const
	{
		return memcmp( data, other.data, sizeof( data ) ) < 0;
	}
};

#include "../src/qcommon/cm_trace_types.h"

/* External engine / database declarations */
extern const char *g_assetNames[ASSET_TYPE_COUNT];
extern ComWorld comWorld;
extern GameWorldMp gameWorldMp;
extern const dvar_s *r_watersim_windDir;
extern std::string g_techsetZoneName;
extern int g_techsetInfoCount;

/* Database / stream */
void DB_ReserveStreamMemory( void );
void DB_FreeStreamMemory( void );
void DB_InitStreamSave( void );
void DB_ResetTempStream( void );
void DB_InitTempStreamSave( void );
void DB_ShutdownStreamSave( void );
void DB_ShutdownTempStreamSave( void );
void *DB_AllocTempStream( int size );
const char *DB_GetXAssetName( const XAsset *asset );
const char *DB_GetXAssetHeaderName( int type, const XAssetHeader *header );
void DB_SetXAssetName( XAsset *asset, const char *name );
int DB_GetXAssetTypeSize( int type );

/* Asset loaders */
XModelPieces *XModelPiecesLoadFile( const char *name, void *( *Alloc )( int ) );
PhysPreset *PhysPresetLoadFile( const char *name, void *( *Alloc )( int ) );
DestructibleDef *DestructibleDefLoadFile( const char *name, void *( *Alloc )( int ) );
XAnimParts *XAnimLoadFile( const char *name, void *( *Alloc )( int ) );
Material *Material_Load( const char *name, int imageTrack );
MaterialTechniqueSet *Material_LoadTechniqueSet( const char *name, int flags );
void R_ShutdownWater( void );
void Material_BeginTechsetInfo( const char *name );
void Material_DumpTechsetInfo( void );
void Material_RecordTechset( const char *name );
void Material_PreloadTechniqueSetOverrides( const char *name );
Font_s *R_LoadFont( const char *name, int imageTrack );
void UI_InitMemory( void );
void UI_InitParse( void );
FxEffectDef *FX_Load( const char *name );
void FX_Shutdown( void );
FxImpactTable *CG_RegisterImpactEffects_Default( void );
FxImpactTable *CG_RegisterImpactEffects( const char *name );
GfxImage *Image_Load( const char *name, unsigned char semantic, unsigned char imageTrack );
void Material_PreLoadAllShaderText( void );
void Material_FreeAll( void );
LoadedSound *SND_LoadSoundFile( const char *name );
void SND_LoadDriverGlobals( SndDriverGlobals *globals );
GfxLightDef *R_LoadLightDef( const char *name );
void R_ResetLightDefLookup( void );
GfxWorld *R_LoadWorldInternal( const char *name );
void StringTable_ParseFileIntoCells( const char *name, StringTable *table );
void PackIndex_LoadObject( const char *name, PackIndex *packIndex );

/* XModel utils */
const XModelLodInfo *XModelGetLodInfo( const XModel *model, int lod );
int XModelGetNumLods( const XModel *model );
int XModelGetCollLod( const XModel *model );

/* Sound alias loading */
void Com_InitSoundAlias( void );
void Com_LoadSoundAliasFile( const char *loadSpec, const char *loadSpecCurGame, const char *csvName );
void Com_MakeSoundAliasesPermanent( snd_alias_list_t *outAliases, SndAliasFileList *outFiles );
int Com_LoadSoundAliasSounds( SndAliasFileList *files );

/* BSP / Collision / Path / Entities / Water */
bool Com_IsBspLoaded( void );
void Com_LoadBsp( const char *filename );
void Com_UnloadBsp( void );
void Com_LoadWorld_LoadObj( const char *name );
void CM_LoadMapData_LoadObj( const char *name, bool usePvs );
void CM_LoadStaticModels( void );
void DynEnt_LoadEntities( void );
MapEnts *CM_LoadMapEnts( const char *name );
void R_InitWaterSimulationBuffers( void );
void R_InitWaterSimulation( void );
void R_WaterSimPrime( const float *eyePos );
int Com_IsLegacyXModelName( const char *name );

/* StringEd / Misc */
const char *SE_Load( const char *file, bool forceEnglish );
void SE_Init( void );
void SE_ShutDown( void );
void Sys_InitMainThread( void );
void SL_Init( void );
void SL_Shutdown( void );
int Info_Validate( const char *s );
char *Info_ValueForKey( const char *s, const char *key );
void Sys_Mkdir( const char *path );
bool I_isupper( int c );
void R_SetMaterialMemory( Material *material, int memory );

struct SndCurveDefaultBuf
{
	unsigned char data[0x180];
	SndCurveDefaultBuf() {}
};

typedef std::pair<std::string, std::string> AssetStackEntry;

/*
=============
Linker_GetAssetStackDepth
=============
*/
// Dead-code reconstruction (not original source)
static size_t Linker_GetAssetStackDepth( const std::vector<AssetStackEntry> &stack )
{
	return stack.size();
}

/* =========================================================================
   Global asset tables and containers
   ========================================================================= */
static std::map<std::string, SndCurveLoadedFile> s_linker_sndFalloffMap;
static std::map<std::string, XAssetHeader> s_linker_assetIndex[ASSET_TYPE_COUNT];
std::set<std::string> g_assetNamesSet[ASSET_TYPE_COUNT];
static std::set<std::string> s_loadedAssets[ASSET_TYPE_COUNT];
static std::set<std::string> s_linker_ignoreAssetSet[ASSET_TYPE_COUNT];
static std::set<std::string> g_linker_referencedPool[ASSET_TYPE_COUNT];
static std::map<std::string, XModelPartsLoad *> s_xmodelPartsTable;
static std::map<std::string, XModelSurfs *> s_linker_xmodelSurfsLookup;
static std::set<AuxAssetRecord> s_auxAssetSet;
static std::map<std::string, snd_alias_list_t *> s_linker_soundAliasFileMap;
static std::map<std::string, MaterialMemoryInfo> g_linker_mtlUsageMap;
static std::map<std::string, LocalizeEntry> s_stringedEntries;
static std::set<const void *> g_zoneAddedAssets;
static std::set<const void *> g_uniquePtrSet;
static std::set<std::string> s_savedStringSet;
static std::vector<AssetStackEntry> g_linker_assetTraceStack;
static std::map<AssetStackEntry, AssetStackEntry> s_linker_depParentMap;
static std::string g_curAssetName;
static std::string g_curSourceFile;
static std::map<std::string, int> g_sndMemoryMap;
static SndCurveDefaultBuf g_linker_defaultCurveBuf;

/* =========================================================================
   Global scalar / POD state
   ========================================================================= */
static bool g_pauseOnError = true;
static bool g_filterColor = true;
static bool g_printSummary = true;

static unsigned char g_imageSemantic = 0;
static bool g_isLevelFastFile = false;
static bool g_progressPrinted = false;
static bool g_authEnabled = false;
static int g_language = 0;
static char g_modDir[260] = { 0 };
FILE *g_globalAssetInfoFile = NULL;
static XAsset *g_assetList = NULL;
const char *g_zoneName = NULL;
static bool g_clipMapSpecified = false;
static bool g_gameWorldSpecified = false;
static bool g_gfxWorldSpecified = false;
bool g_compress = false;
static int g_assetFileEntryCount = 0;
GfxWorld s_world = { 0 };
static SndDriverGlobals g_sndDriverGlobals = { 0 };
static FILE *g_assetFile = NULL;
static int g_fileListCount = 0;
static WORD g_defaultConsoleAttr = 0;
static bool g_comWorldSpecified = false;
static bool g_authSpecified = false;
FILE *g_assetInfoFile = NULL;
static const char **g_argv = NULL;
static int g_argc = 0;
static bool g_impactFxSpecified = false;
static bool g_comWorldLoaded = false;
static bool g_warnNullSounds = false;
static bool g_bestCompression = false;
static char g_platformArg[32] = { 0 };
__declspec(align(128)) clipMap_t cm = { 0 };
static MapEnts g_defaultMapEnts = { 0 };
int marker_linker = 0;
static TraceThreadInfo s_traceThreadInfo[1] = { 0 };
static char g_fileList[LINKER_MAX_FILE_LIST][MAX_QPATH] = { 0 };
static int g_assetCount = 0;
static bool g_cleanup = false;
static bool g_verbose = false;
static bool g_sndMemoryUsage = false;
static bool g_lightgridDebugHeights = false;
static bool g_techsetInfo = false;
bool g_useNullSound = false;
static bool g_wiiSummary = false;
static float g_playerStartOrigin[3] = { 0 };

/* Forward declarations */
void Com_Printf( int channel, const char *fmt, ... );
/*
=============
Com_PrintWarning
=============
*/
void Com_PrintWarning( int channel, const char *fmt, ... );
/*
=============
Com_PrintError
=============
*/
void Com_PrintError( int channel, const char *fmt, ... );
/*
=============
Com_Error
=============
*/
void Com_Error( errorParm_t code, const char *fmt, ... );
/*
=============
LoadZoneCsv
=============
*/
static bool LoadZoneCsv( const char *filename, bool cleanup, bool printProgress, IgnoreType ignore, bool allowTechSet );
static XAssetHeader LoadAssetByType( XAssetType type, const char *name, int *duplicateCheck, int *alreadyLoaded = NULL );
static int LoadAssetEntry( XAssetType type, const char *name, int duplicateCheck );
static void AddAsset( XAssetType type, XAssetHeader header );
void AddXModelRef( XModel *model );

/*
=============
Linker_CalcHalfFovSlope
=============
*/
// Dead-code reconstruction (not original source)
double Linker_CalcHalfFovSlope( double fovRadians )
{
	return tan( fovRadians );
}

/*
=============
Linker_FreeTempBuffer
=============
*/
// Dead-code reconstruction (not original source)
void Linker_FreeTempBuffer( void *buffer )
{
	free( buffer );
}

/*
=============
Linker_WaitForKey
=============
*/
// Dead-code reconstruction (not original source)
int Linker_WaitForKey( void )
{
	return _getch();
}

/*
=============
Linker_PauseBeforeExit
=============
*/
// Dead-code reconstruction (not original source)
void Linker_PauseBeforeExit( void )
{
	printf( "\nPress any key to continue.\n" );
}

/* =========================================================================
   Asset dependency stack scope
   ========================================================================= */
static std::string MakeLowerString( const char *str )
{
	std::string result( str );
	strlwr( &result[0] );
	return result;
}


/*
=============
Linker_AllocStringBuffer
=============
*/
// Dead-code reconstruction (not original source)
static std::string *Linker_AllocStringBuffer( size_t count )
{
	return std::_Allocate( count, (std::string *)0 );
}

struct AssetStackScope
{
	AssetStackScope( const char *name, const char *type );
	~AssetStackScope()
	{
		g_linker_assetTraceStack.pop_back();
	}
};

AssetStackScope::AssetStackScope( const char *name, const char *type )
{
	AssetStackEntry entry( MakeLowerString( name ), type );
	if ( !g_linker_assetTraceStack.empty() )
		s_linker_depParentMap[entry] = g_linker_assetTraceStack.back();
	g_linker_assetTraceStack.push_back( entry );
}

void Linker_GetAssetSourceCsv( const char *name, const char *typeName, std::string *outCsv )
{
	AssetStackEntry key( MakeLowerString( name ), typeName );
	std::map<AssetStackEntry, AssetStackEntry>::iterator it;
	it = s_linker_depParentMap.find( key );
	if ( it != s_linker_depParentMap.end() )
	{
		*outCsv += "|";
		*outCsv += it->second.first;
		*outCsv += "|";
		*outCsv += it->second.second;
		Linker_GetAssetSourceCsv( it->second.first.c_str(), it->second.second.c_str(), outCsv );
	}
}

static std::map<std::string, MenuSource> g_menuFileMap;
static AssetFileEntry g_linker_zoneAssetEntries[0x2000];
static std::vector<std::string> s_errQueue;
static std::vector<std::string> s_linker_warningMessages;

/* =========================================================================
   Console color & printing
   ========================================================================= */
static void CleanupFastFile( void )
{
	if ( g_techsetInfo )
		Material_DumpTechsetInfo();
	free( g_assetList );
	DB_ShutdownStreamSave();
	SL_Shutdown();
	FX_Shutdown();
}

/*
=============
Linker_GetConsoleBufferInfo
=============
*/
// Dead-code reconstruction (not original source)
BOOL Linker_GetConsoleBufferInfo( CONSOLE_SCREEN_BUFFER_INFO *info )
{
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
	return GetConsoleScreenBufferInfo( hConsole, info );
}

BOOL SetConsoleColor( int color )
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
	GetConsoleScreenBufferInfo( hConsole, &info );
	int attr;
	switch ( color )
	{
	case CON_COLOR_RED:
		attr = FOREGROUND_RED | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_GREEN:
		attr = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_YELLOW:
		attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_BLUE:
		attr = FOREGROUND_BLUE | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_CYAN:
		attr = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
		break;
	case CON_COLOR_MAGENTA:
		attr = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
		break;
	default:
		attr = g_defaultConsoleAttr;
		break;
	}
	return SetConsoleTextAttribute( hConsole, (WORD)attr );
}

static void SetConsoleColorChar( char c )
{
	switch ( c )
	{
	case '1':
		SetConsoleColor( CON_COLOR_RED );
		break;
	case '2':
		SetConsoleColor( CON_COLOR_GREEN );
		break;
	case '3':
		SetConsoleColor( CON_COLOR_YELLOW );
		break;
	case '4':
		SetConsoleColor( CON_COLOR_BLUE );
		break;
	case '5':
		SetConsoleColor( CON_COLOR_CYAN );
		break;
	case '6':
		SetConsoleColor( CON_COLOR_MAGENTA );
		break;
	default:
		SetConsoleColor( CON_COLOR_DEFAULT );
		break;
	}
}

/*
=============
Linker_AllocVirtualScratch
=============
*/
// Dead-code reconstruction (not original source)
void *Linker_AllocVirtualScratch( void *oldMem, SIZE_T size )
{
	if ( oldMem )
		VirtualFree( oldMem, 0, MEM_RELEASE );
	if ( !size )
		return NULL;
	return VirtualAlloc( NULL, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE );
}

const char *R_ErrorDescription( long hr )
{
	return "(error message unavailable)";
}

/*
=============
Linker_PrintRawText
=============
*/
// Dead-code reconstruction (not original source)
void Linker_PrintRawText( const char *text )
{
	printf( "%s", text );
}

void Image_PicmipForSemantic( unsigned char semantic, Picmip *picmip )
{
	memset( picmip, 0, sizeof( *picmip ) );
}

void *Material_Alloc( int size )
{
	return DB_AllocStream( size );
}

void Com_Printf( int channel, const char *fmt, ... )
{
	char msg[1024];
	const char *out;
	va_list argptr;

	va_start( argptr, fmt );
	if ( g_verbose || channel == CON_CHANNEL_ERROR || channel == CON_CHANNEL_DONT_FILTER )
	{
		_vsnprintf( msg, sizeof( msg ), fmt, argptr );
		msg[sizeof( msg ) - 1] = 0;
		out = msg;
		if ( msg[0] == '^' && msg[1] )
		{
			SetConsoleColorChar( msg[1] );
			if ( g_filterColor )
				out = msg + 2;
		}
		printf( "%s", out );
		fflush( stdout );
		SetConsoleColor( CON_COLOR_DEFAULT );
	}
}

/*
=============
PrintSummary
=============
*/
static void PrintSummary( void )
{
	int warnCount = (int)s_linker_warningMessages.size();
	int errCount = (int)s_errQueue.size();

	if ( !warnCount && !errCount )
	{
		printf( "\n==================================================\n" );
		printf( "Linker summary:\n" );
		printf( "\nThere were no errors or warnings.\n" );
		printf( "\n==================================================\n" );
		return;
	}

	printf( "\n==================================================\n" );
	printf( "Linker summary:\n" );
	printf( "\nThere %s %i %s and %i %s.\n\n",
		warnCount == 1 ? "was" : "were",
		warnCount,
		warnCount == 1 ? "warning" : "warnings",
		errCount,
		errCount == 1 ? "error" : "errors" );

	if ( warnCount )
	{
		printf( "Warnings:\n" );
		SetConsoleColor( CON_COLOR_YELLOW );
		for ( int i = 0; i < warnCount; ++i )
			printf( "  %s", s_linker_warningMessages[i].c_str() );
		SetConsoleColor( CON_COLOR_DEFAULT );
		if ( errCount )
			printf( "\n" );
	}

	if ( errCount )
	{
		printf( "Errors:\n" );
		SetConsoleColor( CON_COLOR_RED );
		for ( int i = 0; i < errCount; ++i )
			printf( "  %s", s_errQueue[i].c_str() );
		SetConsoleColor( CON_COLOR_DEFAULT );
	}

	if ( g_argc > 1 )
	{
		printf( "\nArguments passed to linker:\n  " );
		for ( int i = 1; i < g_argc; ++i )
			printf( "%s ", g_argv[i] );
		printf( "\n" );
	}
	else
	{
		printf( "No arguments were passed to linker.\n" );
	}

	printf( "\n==================================================\n" );
	fflush( stdout );
}

static int GetErrorsLength( void )
{
	int count = (int)s_errQueue.size();
	int len = 0;
	for ( int i = 0; i < count; ++i )
		len += strlen( s_errQueue[i].c_str() );
	return len;
}

static void CopyErrors( char *buf, int len )
{
	int count = (int)s_errQueue.size();
	for ( int i = 0; i < count; ++i )
	{
		const char *err = s_errQueue[i].c_str();
		int errLen = strlen( err );
		strcpy( buf, err );
		buf += errLen;
		len -= errLen;
	}
	assert( len == 0 );
}

void Com_Error( errorParm_t code, const char *fmt, ... )
{
	char msg[2048];
	va_list argptr;

	va_start( argptr, fmt );
	_vsnprintf( msg, sizeof( msg ), fmt, argptr );
	msg[sizeof( msg ) - 1] = 0;

	SetConsoleColor( CON_COLOR_RED );
	printf( "\n" );
	printf( "********************************************************************************\n" );
	printf( "UNRECOVERABLE ERROR:\n" );
	printf( "  %s\n", msg );
	printf( "\n" );
	printf( "Linker will now terminate.\n" );
	printf( "********************************************************************************\n" );
	SetConsoleColor( CON_COLOR_DEFAULT );

	if ( msg[0] )
	{
		std::string errMsg = "(!) UNRECOVERABLE ERROR: ";
		errMsg += msg;
		s_errQueue.push_back( errMsg );
	}

	PrintSummary();

	if ( g_pauseOnError )
	{
		printf( "\nPress any key to continue.\n" );
		_getch();
	}
	exit( 1 );
}

void Com_PrintWarning( int channel, const char *fmt, ... )
{
	char msg[1024];
	char *dest;
	int destSize;
	const char *out;
	va_list argptr;

	va_start( argptr, fmt );
	if ( fmt[0] != '^' )
	{
		msg[0] = '^';
		msg[1] = '3';
		dest = msg + 2;
		destSize = sizeof( msg ) - 2;
	}
	else
	{
		dest = msg;
		destSize = sizeof( msg );
	}
	_vsnprintf( dest, destSize, fmt, argptr );
	msg[sizeof( msg ) - 1] = 0;

	out = msg;
	SetConsoleColor( CON_COLOR_YELLOW );
	if ( msg[0] == '^' && msg[1] )
	{
		SetConsoleColorChar( msg[1] );
		if ( g_filterColor )
			out = msg + 2;
	}

	if ( g_progressPrinted )
	{
		printf( "\n" );
		g_progressPrinted = false;
	}

	printf( "%s", out );
	fflush( stdout );
	SetConsoleColor( CON_COLOR_DEFAULT );

	if ( out[0] )
		s_linker_warningMessages.push_back( out );
}

void Com_PrintError( int channel, const char *fmt, ... )
{
	char msg[1024];
	char *dest;
	int destSize;
	const char *out;
	va_list argptr;

	va_start( argptr, fmt );
	if ( fmt[0] != '^' )
	{
		msg[0] = '^';
		msg[1] = '1';
		dest = msg + 2;
		destSize = sizeof( msg ) - 2;
	}
	else
	{
		dest = msg;
		destSize = sizeof( msg );
	}
	_vsnprintf( dest, destSize, fmt, argptr );
	msg[sizeof( msg ) - 1] = 0;

	out = msg;
	SetConsoleColor( CON_COLOR_RED );
	if ( msg[0] == '^' && msg[1] )
	{
		SetConsoleColorChar( msg[1] );
		if ( g_filterColor )
			out = msg + 2;
	}

	if ( g_progressPrinted )
	{
		printf( "\n" );
		g_progressPrinted = false;
	}

	printf( "%s", out );
	fflush( stdout );
	SetConsoleColor( CON_COLOR_DEFAULT );

	if ( out[0] )
		s_errQueue.push_back( out );
}

/* =========================================================================
   CSV parsing & asset name helpers
   ========================================================================= */
static void ParseCsvToken( char *out, const char **text )
{
	const char *p = *text;
	bool leading = true;
	int i;

	for ( i = 0; i < 1023; ++i, ++p )
	{
		char c = (char)tolower( *p );
		if ( c <= ' ' )
		{
			if ( !c || !leading )
				break;
		}
		else
		{
			if ( c == ',' )
			{
				++p;
				break;
			}
			if ( c == '\\' )
				c = '/';
			leading = false;
			*out++ = c;
		}
	}
	*out = 0;
	*text = p;
}

/* =========================================================================
   Simple Asset Load_* callbacks & engine helpers
   ========================================================================= */
static XAssetHeader Load_XModelPieces( const char *name )
{
	XAssetHeader header;
	header.data = XModelPiecesLoadFile( name, DB_AllocStream );
	if ( header.data )
		((XModelPieces *)header.data)->name = name;
	return header;
}

static XAssetHeader Load_PhysPreset( const char *name )
{
	XAssetHeader header;
	header.data = PhysPresetLoadFile( name, DB_AllocStream );
	if ( header.data )
		((PhysPreset *)header.data)->name = name;
	return header;
}

static XAssetHeader Load_PhysConstraints( const char *name )
{
	XAssetHeader header;
	header.data = PhysConstraintsLoadFile( name, DB_AllocStream );
	if ( header.data )
		((PhysConstraints *)header.data)->name = const_cast<char *>( name );
	return header;
}

static XAssetHeader Load_DestructibleDef( const char *name )
{
	XAssetHeader header;
	header.data = DestructibleDefLoadFile( name, DB_AllocStream );
	if ( header.data )
		((DestructibleDef *)header.data)->name = name;
	return header;
}

static XAssetHeader Load_XAnimParts( const char *name )
{
	XAssetHeader header;
	XAnimParts *parts = XAnimLoadFile( name, DB_AllocStream );
	if ( parts )
		parts->name = name;
	header.data = parts;
	return header;
}

static XAssetHeader Load_XModel( const char *name )
{
	XAssetHeader header;
	header.model = XModelLoad( name, DB_AllocStream, DB_AllocStream );
	if ( header.model )
		header.model->name = name;
	else
		Com_PrintError( CON_CHANNEL_SYSTEM, "\tfailed loading xmodel '%s' for asset '%s' found in source file '%s'\n", name, g_curAssetName.c_str(), g_curSourceFile.c_str() );
	AddXModelRef( header.model );
	return header;
}

static XAssetHeader Load_Material( const char *name )
{
	XAssetHeader header;
	header.material = Material_Load( name, 0 );
	return header;
}

static XAssetHeader Load_TechniqueSet( const char *name )
{
	XAssetHeader header;
	header.data = Material_LoadTechniqueSet( name, 1 );
	return header;
}

static XAssetHeader Load_Font( const char *name )
{
	XAssetHeader header;
	header.font = R_LoadFont( name, 0 );
	return header;
}

static XAssetHeader Load_MenuList( const char *name )
{
	XAssetHeader header;
	MenuList *copy = (MenuList *)DB_AllocStream( sizeof( MenuList ) );
	MenuList *loaded;
	if ( strstr( name, ".menu" ) )
		loaded = UI_LoadMenu( name, 0 );
	else
		loaded = UI_LoadMenus( name, 0 );
	*copy = *loaded;
	header.menuList = copy;
	return header;
}

static XAssetHeader Load_Fx( const char *name )
{
	XAssetHeader header;
	header.data = FX_Load( name );
	return header;
}

static XAssetHeader Load_ImpactFx( const char *name )
{
	XAssetHeader header;
	if ( g_impactFxSpecified )
	{
		Com_Printf( CON_CHANNEL_SYSTEM, "ERROR in entry 'impactfx,%s': multiple impactfx entries not allowed\n", name );
		header.impactFx = NULL;
		return header;
	}
	g_impactFxSpecified = true;
	if ( !stricmp( name, "default" ) )
	{
		header.impactFx = CG_RegisterImpactEffects_Default();
		return header;
	}
	if ( !_stricmp( name, "void" ) )
		name = NULL;
	header.impactFx = CG_RegisterImpactEffects( name );
	return header;
}

static XAssetHeader Load_Image( const char *name )
{
	XAssetHeader header;
	header.image = Image_Load( name, g_imageSemantic, 0 );
	return header;
}

static void CleanAssetName( char *dest, const char *src, int destSize )
{
	if ( dest != src )
		I_strncpyz( dest, src, destSize );
	for ( char *p = dest; *p; ++p )
	{
		if ( *p == '\\' )
			*p = '/';
		if ( I_isupper( *p ) )
			*p += 32;
	}
}

static XAssetHeader Load_LoadedSound( const char *name )
{
	XAssetHeader header;
	header.data = SND_LoadSoundFile( name );
	return header;
}

static void ParsePlayerStartOrigin( const SpawnVar *spawnVar )
{
	const char *originStr;
	G_SpawnString( spawnVar, "origin", "", &originStr );
	if ( originStr && *originStr )
		sscanf( originStr, "%f %f %f", &g_playerStartOrigin[0], &g_playerStartOrigin[1], &g_playerStartOrigin[2] );
}

static void CM_InitTraceThreadInfo( void )
{
	s_traceThreadInfo[0].checkcount.global = 0;
	s_traceThreadInfo[0].checkcount.partitions = (int *)Hunk_AllocInternal( cm.partitionCount * sizeof( int ) );
	s_traceThreadInfo[0].box_brush = (cbrush_t *)Hunk_AllocInternal( sizeof( cbrush_t ) );
	*s_traceThreadInfo[0].box_brush = *cm.box_brush;
	s_traceThreadInfo[0].box_model = (cmodel_t *)Hunk_AllocInternal( sizeof( cmodel_t ) );
	*s_traceThreadInfo[0].box_model = cm.box_model;
}

void CM_GetTraceThreadInfo( TraceThreadInfo *out )
{
	out->checkcount.global = s_traceThreadInfo[0].checkcount.global;
	out->checkcount.partitions = s_traceThreadInfo[0].checkcount.partitions;
	out->box_brush = s_traceThreadInfo[0].box_brush;
	out->box_model = s_traceThreadInfo[0].box_model;
	out->geoms = s_traceThreadInfo[0].geoms;
}

static XAssetHeader Load_LightDef( const char *name )
{
	XAssetHeader header;
	header.lightDef = R_LoadLightDef( name );
	return header;
}

static XAssetHeader Load_SndDriverGlobals( const char *name )
{
	XAssetHeader header;
	header.sndDriverGlobals = (SndDriverGlobals *)Hunk_AllocLowInternal( sizeof( SndDriverGlobals ) );
	SND_LoadDriverGlobals( header.sndDriverGlobals );
	return header;
}

static XAssetHeader Load_UiMap( const char *name )
{
	XAssetHeader header;
	UI_MapLoadInfo( name );
	header.data = NULL;
	return header;
}

static XAssetHeader Load_StringTable( const char *name )
{
	XAssetHeader header;
	StringTable *table = (StringTable *)DB_AllocStream( sizeof( StringTable ) );
	memset( table, 0, sizeof( StringTable ) );
	StringTable_ParseFileIntoCells( name, table );
	header.data = table;
	return header;
}

static XAssetHeader Load_PackIndex( const char *name )
{
	XAssetHeader header;
	PackIndex *packIndex = (PackIndex *)DB_AllocStream( sizeof( PackIndex ) );
	memset( packIndex, 0, sizeof( PackIndex ) );
	PackIndex_LoadObject( name, packIndex );
	header.data = packIndex;
	return header;
}

GfxImage *Image_Alloc( const char *name, unsigned char category, unsigned char semantic, unsigned char track )
{
	size_t nameLen = strlen( name ) + 1;
	size_t totalSize = sizeof( GfxImage ) + nameLen;
	GfxImage *image = (GfxImage *)DB_AllocStream( totalSize );
	memset( image, 0, totalSize );
	image->name = (const char *)(image + 1);
	memcpy( (void *)image->name, name, nameLen );
	image->category = category;
	image->semantic = semantic;
	return image;
}

void Save_GfxTextureLoadCustom( GfxImageLoadDef **loadDefPtr, GfxImage *image )
{
	GfxImageLoadDef *loadDef = *loadDefPtr;
	if ( !loadDef->resourceSize && image->category != IMG_CATEGORY_WATER )
	{
		unsigned int size = Image_GetCardMemoryAmount( loadDef->flags, (_D3DFORMAT)loadDef->format, (short)loadDef->dimensions[0], (short)loadDef->dimensions[1], (short)loadDef->dimensions[2] );
		DB_AddExternalDataSize( size );
	}
}

void *Com_TempAllocSoundAliasMemory( int size, const char *name )
{
	return DB_AllocTempStream( size );
}

void Com_ReserveSoundAliasHash( int aliasCount )
{
}

void R_FinishStaticVertexBuffer( IDirect3DVertexBuffer9 *vb )
{
}

void R_LoadWorldCleanup( void )
{
}

void Material_Free( Material *material )
{
}

void R_FreeWaterMemory( void *ptr )
{
}

bool Material_IsStub( const Material *material )
{
	return !material || !material->techniqueSet;
}

void *Hunk_Alloc( int size, const char *name, int type )
{
	if ( size )
		return DB_AllocStream( size );
	return NULL;
}

void *Hunk_AllocateTempMemoryHigh( int size, const char *name )
{
	return DB_AllocStream( size );
}

void CM_Hunk_CheckTempMemoryHighClear( void )
{
}

void CM_Hunk_ClearTempMemoryHigh( void )
{
}

int SEH_GetCurrentLanguage( void )
{
	return g_language;
}

static void CleanupTempCsvFiles( void )
{
	char filename[1024];
	_finddata_t findData;

	Com_sprintf( filename, sizeof( filename ), "../zone_source/_internal*.csv" );
	intptr_t handle = _findfirst( filename, &findData );
	intptr_t res = handle;
	while ( res != -1 )
	{
		Com_sprintf( filename, sizeof( filename ), "../zone_source/%s", findData.name );
		remove( filename );
		res = _findnext( handle, &findData );
	}
	_findclose( res );
}

static void InitLinker( void )
{
	char basePath[256];
	char cwd[256];

	_getcwd( cwd, sizeof( cwd ) );
	Com_sprintf( basePath, sizeof( basePath ), "%s\\..", cwd );
	Dvar_SetStringByName( "fs_basepath", basePath );
	Sys_InitMainThread();
	FS_InitFilesystem( g_modDir );
	Com_InitHunkMemory();
	Item_SetupKeywordHash();
	Menu_SetupKeywordHash();
	SE_Init();
	CleanupTempCsvFiles();
	DB_ReserveStreamMemory();
}

void PrintProgress( const char *stage )
{
	if ( !g_verbose )
	{
		Com_Printf( CON_CHANNEL_DONT_FILTER, "%s...", stage );
		g_progressPrinted = true;
	}
}

static bool IsLevelFastFile( const char *zoneName )
{
	if ( !I_stricmp( zoneName, "code_post_gfx" ) )
		return false;
	if ( !I_stricmp( zoneName, "code_post_gfx_mp" ) )
		return false;
	if ( !I_stricmp( zoneName, "common" ) )
		return false;
	if ( !I_stricmp( zoneName, "common_mp" ) )
		return false;
	if ( !I_stricmp( zoneName, "ui" ) )
		return false;
	if ( !I_stricmp( zoneName, "ui_mp" ) )
		return false;
	unsigned int len = strlen( zoneName );
	if ( len > 5 && !I_stricmp( zoneName + len - 5, "_load" ) )
		return false;
	return true;
}

bool Image_DelayLoadPixels( void )
{
	return g_isLevelFastFile;
}

/* =========================================================================
   Asset container management, Material memory, XModel cache, Sound aliases
   ========================================================================= */

/*
=============
Linker_FindLocalizedEntry
=============
*/
// Dead-code reconstruction (not original source)
const LocalizeEntry *Linker_FindLocalizedEntry( const std::string &name )
{
	std::map<std::string, LocalizeEntry>::iterator it = s_stringedEntries.find( name );
	if ( it != s_stringedEntries.end() )
		return &it->second;
	return NULL;
}


/*
=============
Linker_HasXModelParts
=============
*/
// Dead-code reconstruction (not original source)
bool Linker_HasXModelParts( const std::string &name )
{
	return s_xmodelPartsTable.find( name ) != s_xmodelPartsTable.end();
}

void R_FinalizeMaterialMemory( void )
{
	std::map<std::string, MaterialMemoryInfo>::iterator it;

	s_world.materialMemoryCount = 0;
	for ( it = g_linker_mtlUsageMap.begin(); it != g_linker_mtlUsageMap.end(); it++ )
	{
		if ( it->second.memory )
			s_world.materialMemoryCount++;
	}
	if ( s_world.materialMemoryCount )
	{
		s_world.materialMemory = (MaterialMemory *)Hunk_AllocInternal( s_world.materialMemoryCount * sizeof( MaterialMemory ) );
		int index = 0;
		for ( it = g_linker_mtlUsageMap.begin(); it != g_linker_mtlUsageMap.end(); it++ )
		{
			MaterialMemoryInfo *info = &it->second;
			int memory = info->memory;
			if ( memory )
			{
				MaterialMemory *entry = &s_world.materialMemory[index];
				entry->material = info->material;
				entry->memory = memory;
				index++;
			}
		}
	}
}

void Material_ForEachMaterial( void ( *func )( XAssetHeader, void * ), void *data )
{
	std::map<std::string, XAssetHeader>::iterator it;
	for ( it = s_linker_assetIndex[ASSET_TYPE_MATERIAL].begin(); it != s_linker_assetIndex[ASSET_TYPE_MATERIAL].end(); it++ )
	{
		XAssetHeader header = it->second;
		if ( header.material )
			func( header, data );
	}
}

void R_ForEachLightDef( void ( *func )( XAssetHeader, void * ), void *data )
{
	std::map<std::string, XAssetHeader>::iterator it;
	for ( it = s_linker_assetIndex[ASSET_TYPE_LIGHT_DEF].begin(); it != s_linker_assetIndex[ASSET_TYPE_LIGHT_DEF].end(); it++ )
	{
		XAssetHeader header = it->second;
		if ( header.lightDef )
			func( header, data );
	}
}

XModelPartsLoad *XModelPartsFindData( const char *name )
{
	std::map<std::string, XModelPartsLoad *>::iterator it;
	it = s_xmodelPartsTable.find( name );
	if ( it != s_xmodelPartsTable.end() )
		return it->second;
	return NULL;
}

XModelSurfs *XModelSurfsFindData( const char *name )
{
	std::map<std::string, XModelSurfs *>::iterator it;
	it = s_linker_xmodelSurfsLookup.find( name );
	if ( it != s_linker_xmodelSurfsLookup.end() )
		return it->second;
	return NULL;
}

static bool IsAssetReferenced( XAssetType type, const char *name )
{
	return g_linker_referencedPool[type].find( name ) != g_linker_referencedPool[type].end();
}

static int IsAssetIgnored( XAssetType type, const char *name )
{
	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, name, sizeof( cleanName ) );
	std::set<std::string> *assetSet = &s_linker_ignoreAssetSet[type];
	std::set<std::string>::iterator it;
	it = assetSet->find( cleanName );
	return it != assetSet->end();
}

static void AddErrorRawfile( const char *zoneName )
{
	int len = GetErrorsLength();
	char *buf = (char *)DB_AllocStream( len + 1 );
	CopyErrors( buf, len );
	buf[len] = 0;
	RawFile *raw = (RawFile *)DB_AllocStream( sizeof( RawFile ) );
	raw->name = zoneName;
	raw->len = len;
	raw->buffer = buf;
	XAssetHeader header;
	header.rawfile = raw;
	AddAsset( ASSET_TYPE_RAWFILE, header );
}

static void MarkAssetReferenced( XAssetType type, const char *name )
{
	g_linker_referencedPool[type].insert( name );
}

static void RemoveFromSet( const char *name, std::set<std::string> &assetSet )
{
	std::set<std::string>::iterator it;
	it = assetSet.find( name );
	if ( it != assetSet.end() )
		assetSet.erase( it );
}

static void AddAsset( XAssetType type, XAssetHeader header )
{
	if ( !header.data )
		return;
	if ( g_zoneAddedAssets.find( header.data ) != g_zoneAddedAssets.end() )
		return;
	g_zoneAddedAssets.insert( header.data );
	g_assetList[g_assetCount].type = type;
	g_assetList[g_assetCount].header = header;
	g_assetCount++;
}

/*
=============
StubIgnoredAssets
=============
*/
static void StubIgnoredAssets( void )
{
	XAsset asset;
	std::map<std::string, XAssetHeader>::iterator it;

	for ( int type = 0; type < ASSET_TYPE_COUNT; ++type )
	{
		asset.type = (XAssetType)type;
		if ( type == ASSET_TYPE_SOUND )
			continue;

		std::map<std::string, XAssetHeader> *assetMap = &s_linker_assetIndex[type];
		std::set<std::string> *ignoreSet = &s_linker_ignoreAssetSet[type];
		for ( it = assetMap->begin(); it != assetMap->end(); it++ )
		{
			if ( ignoreSet->find( it->first.c_str() ) == ignoreSet->end() )
				continue;

			asset.header = it->second;
			if ( !asset.header.data )
				continue;

			const char *name = DB_GetXAssetName( &asset );
			unsigned int size = DB_GetXAssetTypeSize( asset.type );
			memset( asset.header.data, 0, size );
			char *stubName = (char *)DB_AllocStream( strlen( name ) + 2 );
			stubName[0] = STUB_ASSET_PREFIX;
			strcpy( stubName + 1, name );
			DB_SetXAssetName( &asset, stubName );
		}
	}
}

/*
=============
WriteAssetList
=============
*/
static void WriteAssetList( void )
{
	XAsset asset;
	std::map<std::string, XAssetHeader>::iterator it;

	for ( int type = 0; type < ASSET_TYPE_COUNT; ++type )
	{
		asset.type = (XAssetType)type;
		if ( type == ASSET_TYPE_SOUND )
			continue;

		std::map<std::string, XAssetHeader> *assetMap = &s_linker_assetIndex[type];
		std::set<std::string> *ignoreSet = &s_linker_ignoreAssetSet[type];
		std::set<std::string> *writtenSet = &g_assetNamesSet[type];
		for ( it = assetMap->begin(); it != assetMap->end(); it++ )
		{
			const char *key = it->first.c_str();
			if ( ignoreSet->find( key ) != ignoreSet->end() )
				continue;

			asset.header = it->second;
			if ( !asset.header.data )
				continue;

			switch ( asset.type )
			{
			case ASSET_TYPE_UI_MAP:
			case ASSET_TYPE_LOCALIZE_ENTRY:
			case ASSET_TYPE_SNDDRIVER_GLOBALS:
			case ASSET_TYPE_AITYPE:
			case ASSET_TYPE_MPTYPE:
			case ASSET_TYPE_CHARACTER:
			case ASSET_TYPE_XMODELALIAS:
				break;
			default:
				if ( writtenSet->find( DB_GetXAssetName( &asset ) ) == writtenSet->end() )
					continue;
				break;
			}
			fprintf( g_assetFile, "%s,%s\n", g_assetNames[asset.type], key );
		}
	}
}

static int CheckAndMarkLoaded( const char *name, XAssetType type, int *duplicateCheck )
{
	if ( type != ASSET_TYPE_MENU )
	{
		char cleanName[MAX_QPATH];
		CleanAssetName( cleanName, name, sizeof( cleanName ) );
		std::set<std::string> *assetSet = &s_loadedAssets[type];
		std::set<std::string>::iterator iter;
		iter = assetSet->find( cleanName );
		if ( iter != assetSet->end() )
		{
			if ( *duplicateCheck == 1 && !IsAssetReferenced( type, name ) )
			{
				*duplicateCheck = 0;
				MarkAssetReferenced( type, name );
			}
			return 1;
		}
		if ( *duplicateCheck == 1 )
			MarkAssetReferenced( type, name );
		assetSet->insert( cleanName );
		return 0;
	}
	return 1;
}

static int MarkAssetIgnored( XAssetType type, const char *name )
{
	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, name, sizeof( cleanName ) );
	std::set<std::string> *assetSet = &s_linker_ignoreAssetSet[type];
	std::set<std::string>::iterator iter;
	iter = assetSet->find( cleanName );
	if ( iter != assetSet->end() )
		return 1;
	assetSet->insert( cleanName );
	return 0;
}

static void ClearAssetTables( void )
{
	for ( int i = 0; i < ASSET_TYPE_COUNT; ++i )
	{
		s_linker_assetIndex[i].clear();
		g_linker_referencedPool[i].clear();
		s_loadedAssets[i].clear();
		s_linker_ignoreAssetSet[i].clear();
	}
	g_menuFileMap.clear();
	s_xmodelPartsTable.clear();
	s_linker_xmodelSurfsLookup.clear();
	s_savedStringSet.clear();
	s_auxAssetSet.clear();
	s_linker_soundAliasFileMap.clear();
	g_linker_mtlUsageMap.clear();
	s_stringedEntries.clear();
	g_zoneAddedAssets.clear();
	g_uniquePtrSet.clear();

	g_clipMapSpecified = false;
	g_comWorldSpecified = false;
	g_comWorldLoaded = false;
	g_gfxWorldSpecified = false;
	R_ShutdownWater();
	Material_FreeAll();
	s_linker_sndFalloffMap.clear();
}

static void ResetLinker( const char *zoneName )
{
	g_assetCount = 0;
	g_assetList = (XAsset *)malloc( MAX_ASSET_COUNT * sizeof( XAsset ) );
	g_impactFxSpecified = false;
	ClearAssetTables();
	SL_Init();
	DB_InitStreamSave();
	String_Init();
	Hunk_Clear();
	BG_LoadPlayerAnimTypes();
	Material_PreLoadAllShaderText();
	R_ResetLightDefLookup();
	if ( g_techsetInfo )
		Material_BeginTechsetInfo( zoneName );
}

static XAssetHeader Com_DuplicateSoundAlias( const snd_alias_list_t *src, const char *name )
{
	std::string unusedStr;
	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, name, sizeof( cleanName ) );
	if ( src->aliasName && IsAssetIgnored( ASSET_TYPE_SOUND, src->aliasName ) )
		MarkAssetIgnored( ASSET_TYPE_SOUND, cleanName );

	XAssetHeader *slot = &s_linker_assetIndex[ASSET_TYPE_SOUND][cleanName];
	snd_alias_list_t *copy = (snd_alias_list_t *)DB_AllocStream( sizeof( snd_alias_list_t ) );
	slot->sound = copy;
	*copy = *src;
	slot->sound->aliasName = s_linker_assetIndex[ASSET_TYPE_SOUND].find( cleanName )->first.c_str();
	return *slot;
}

static XAssetHeader Load_Sound( const char *name )
{
	snd_alias_list_t empty = { 0, 0, 0 };
	return Com_DuplicateSoundAlias( &empty, name );
}

void SE_RegisterLocalizedString( const char *name, const char *value )
{
	LocalizeEntry *entry = &s_stringedEntries[name];
	entry->name = s_stringedEntries.find( name )->first.c_str();
	entry->value = (const char *)DB_AllocStream( strlen( value ) + 1 );
	strcpy( (char *)entry->value, value );
	XAssetHeader header;
	header.localize = entry;
	AddAsset( ASSET_TYPE_LOCALIZE_ENTRY, header );
}

void XModelPartsSetData( const char *name, XModelPartsLoad *parts, void *( *Alloc )( int ) )
{
	s_xmodelPartsTable[name] = parts;
}

void XModelSurfsSetData( const char *name, XModelSurfs *surfs, void *( *Alloc )( int ) )
{
	s_linker_xmodelSurfsLookup[name] = surfs;
}

MaterialMemoryInfo *R_GetMaterialMemory( Material *material )
{
	std::map<std::string, MaterialMemoryInfo>::iterator it;
	it = g_linker_mtlUsageMap.find( material->info.name );
	if ( it != g_linker_mtlUsageMap.end() )
		return &it->second;
	MaterialMemoryInfo *info = &g_linker_mtlUsageMap[material->info.name];
	memset( info, 0, sizeof( *info ) );
	info->material = material;
	return info;
}

LoadedSound *Com_LoadSoundFile( const char *name )
{
	CleanAssetName( (char *)name, name, INT_MAX );
	std::map<std::string, XAssetHeader>::iterator it;
	it = s_linker_assetIndex[ASSET_TYPE_LOADED_SOUND].find( name );
	if ( it != s_linker_assetIndex[ASSET_TYPE_LOADED_SOUND].end() )
		return (LoadedSound *)it->second.data;
	LoadedSound *snd = SND_LoadSoundFile( name );
	s_linker_assetIndex[ASSET_TYPE_LOADED_SOUND][name].data = snd;
	return snd;
}

bool Com_AddSoundAliasList( const char *name, snd_alias_list_t *list )
{
	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, name, sizeof( cleanName ) );
	if ( s_linker_soundAliasFileMap.find( cleanName ) != s_linker_soundAliasFileMap.end() )
		return false;
	s_linker_soundAliasFileMap[cleanName] = list;
	return true;
}

void *Com_SoundAliasAlloc( int size, const char *category, int type )
{
	if ( g_sndMemoryMap.find( category ) == g_sndMemoryMap.end() )
		g_sndMemoryMap[category] = 0;
	g_sndMemoryMap[category] = g_sndMemoryMap[category] + size;
	return DB_AllocStream( size );
}

Material *Material_RegisterAlias( Material *src, const char *name )
{
	std::string unusedStr;
	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, name, sizeof( cleanName ) );
	if ( IsAssetIgnored( ASSET_TYPE_MATERIAL, src->info.name ) )
		MarkAssetIgnored( ASSET_TYPE_MATERIAL, cleanName );

	XAssetHeader *slot = &s_linker_assetIndex[ASSET_TYPE_MATERIAL][cleanName];
	if ( !slot->material )
	{
		slot->material = (Material *)DB_AllocStream( sizeof( Material ) );
		memcpy( slot->material, src, sizeof( Material ) );
		slot->material->info.name = s_linker_assetIndex[ASSET_TYPE_MATERIAL].find( cleanName )->first.c_str();
		AddAsset( ASSET_TYPE_MATERIAL, *slot );
	}
	return slot->material;
}

/* =========================================================================
   Menu, PathNodes, WaterSim, World/BSP, RawFile, Localize, Weapon, Entities
   ========================================================================= */
menuDef_t *UI_RegisterMenu( menuDef_t *menu, const char *filename, int lineNum )
{
	const char *menuName = menu->window.name;
	AssetStackScope scope( menuName, g_assetNames[ASSET_TYPE_MENU] );
	std::map<std::string, XAssetHeader>::iterator it;
	it = s_linker_assetIndex[ASSET_TYPE_MENU].find( menuName );
	MenuSource *src = &g_menuFileMap[menuName];
	if ( it != s_linker_assetIndex[ASSET_TYPE_MENU].end() )
	{
		if ( _stricmp( "default_menu", menu->window.name ) && (lineNum != src->lineNum || _stricmp( filename, src->filename )) )
			Com_Error( ERR_DROP, "duplicate menu name '%s'\n", menu->window.name );
		return it->second.menu;
	}
	I_strncpyz( src->filename, filename, sizeof( src->filename ) );
	src->lineNum = lineNum;
	XAssetHeader *header = &s_linker_assetIndex[ASSET_TYPE_MENU][menuName];
	header->menu = menu;
	return menu;
}

static void LoadPathNodes( const char *name )
{
	SpawnVar spawnVar;
	const char *classname;

	gameWorldSp.name = _strdup( name );
	Path_InitStatic( 1 );
	Path_CreateNodes();
	G_ResetEntityParsePoint();
	if ( !G_ParseSpawnVars( &spawnVar ) )
		Com_Error( ERR_DROP, "GScr_LoadScriptsAndAnimsForEntities: no entities" );
	while ( G_ParseSpawnVars( &spawnVar ) )
	{
		G_SpawnString( &spawnVar, "classname", "", &classname );
		if ( !strncmp( classname, "node_", 5 ) )
			G_SpawnPathnodeStatic( &spawnVar, classname );
	}
	Path_BuildChains();
	Path_LoadPaths();
	Path_FindOverlappingNodes();
}

static void LoadWaterSimulation( void )
{
	SpawnVar spawnVar;
	const char *waterDir;

	G_ResetEntityParsePoint();
	if ( !G_ParseSpawnVars( &spawnVar ) )
		Com_Error( ERR_DROP, "LoadWaterSimulation: no entities" );
	G_SpawnString( &spawnVar, "waterdirection", "", &waterDir );
	if ( waterDir[0] )
	{
		R_InitWaterSimulationBuffers();
		R_InitWaterSimulation();
		Dvar_SetFromString( r_watersim_windDir, waterDir );
		R_WaterSimPrime( g_playerStartOrigin );
	}
}

static XAssetHeader Load_ComMap( const char *name )
{
	XAssetHeader header;
	if ( g_comWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_COMWORLD], name );
		header.data = NULL;
		return header;
	}
	g_comWorldSpecified = true;
	if ( !g_comWorldLoaded )
	{
		g_comWorldLoaded = true;
		if ( Com_IsBspLoaded() )
		{
			Com_LoadWorld_LoadObj( name );
		}
		else
		{
			Com_LoadBsp( name );
			Com_LoadWorld_LoadObj( name );
			Com_UnloadBsp();
		}
	}
	header.data = &comWorld;
	return header;
}

static XAssetHeader Load_GameMapSP( const char *name )
{
	XAssetHeader header;
	if ( g_gameWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_GAMEWORLD_SP], name );
		header.data = NULL;
		return header;
	}
	g_gameWorldSpecified = true;
	LoadPathNodes( name );
	header.data = &gameWorldSp;
	return header;
}

static XAssetHeader Load_GameMapMP( const char *name )
{
	XAssetHeader header;
	if ( g_gameWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_GAMEWORLD_MP], name );
		header.data = NULL;
		return header;
	}
	g_gameWorldSpecified = true;
	LoadPathNodes( name );
	memcpy( &gameWorldMp, &gameWorldSp, sizeof( gameWorldMp ) );
	memset( &gameWorldSp, 0, sizeof( gameWorldSp ) );
	header.data = &gameWorldMp;
	return header;
}

static XAssetHeader Load_MapEnts( const char *name )
{
	XAssetHeader header;
	if ( MapEnts_HasFileName() )
	{
		header.data = MapEnts_Load( name );
		return header;
	}
	if ( Com_IsBspLoaded() )
	{
		header.data = CM_LoadMapEnts( name );
		return header;
	}
	Com_PrintError( CON_CHANNEL_ERROR, "ERROR: BSP not loaded.  You shouldn't directly include a map_ents asset in the fast file csv.  You should include the col_map asset instead.\n" );
	header.data = NULL;
	return header;
}

/*
=============
Load_GfxMap
=============
*/
static XAssetHeader Load_GfxMap( const char *name )
{
	XAssetHeader header;
	if ( g_gfxWorldSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_GFXWORLD], name );
		header.world = NULL;
		return header;
	}
	g_gfxWorldSpecified = true;
	if ( Com_IsBspLoaded() )
	{
		header.world = R_LoadWorldInternal( name );
	}
	else
	{
		Com_LoadBsp( name );
		if ( !g_clipMapSpecified )
		{
			CM_LoadMapData_LoadObj( name, true );
			CM_LoadStaticModels();
			DynEnt_LoadEntities();
			CM_InitTraceThreadInfo();
		}
		if ( !g_comWorldLoaded )
		{
			g_comWorldLoaded = true;
			Com_LoadWorld_LoadObj( name );
		}
		header.world = R_LoadWorldInternal( name );
		Com_UnloadBsp();
	}
	return header;
}

static XAssetHeader Load_RawFile( const char *name )
{
	XAssetHeader header;
	int file;
	int len = FS_FOpenFileRead( name, &file );
	if ( !file )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "^1ERROR: Could not open '%s'\n", name );
		header.rawfile = NULL;
		return header;
	}
	char *buf = (char *)DB_AllocStream( len + 1 );
	FS_Read( buf, len, file );
	FS_FCloseFile( file );
	buf[len] = 0;
	RawFile *raw = (RawFile *)DB_AllocStream( sizeof( RawFile ) );
	raw->name = name;
	raw->len = len;
	raw->buffer = buf;
	header.rawfile = raw;
	return header;
}

static XAssetHeader Load_Localize( const char *name )
{
	char path[64];
	Com_sprintf( path, sizeof( path ), "localizedstrings/%s.str", name );
	const char *err = SE_Load( path, false );
	if ( err )
		Com_PrintError( CON_CHANNEL_SYSTEM, "^1Localization ERROR: %s\n", err );
	XAssetHeader header;
	header.localize = NULL;
	return header;
}

static Material *Material_EnsureValid( const char *name, Material *material )
{
	if ( !material )
	{
		if ( name[0] != '$' )
			Com_PrintError( CON_CHANNEL_SYSTEM, "\tfailed loading material '%s' for asset '%s' found in source file '%s'\n", name, g_curAssetName.c_str(), g_curSourceFile.c_str() );

		char cleanName[MAX_QPATH];
		CleanAssetName( cleanName, name, sizeof( cleanName ) );
		MarkAssetIgnored( ASSET_TYPE_MATERIAL, cleanName );
		Material *stub = (Material *)DB_AllocStream( sizeof( Material ) );
		char *nameCopy = (char *)DB_AllocStream( strlen( cleanName ) + 1 );
		strcpy( nameCopy, cleanName );
		stub->info.name = nameCopy;
		s_linker_assetIndex[ASSET_TYPE_MATERIAL][cleanName].material = stub;
		XAssetHeader header;
		header.material = stub;
		AddAsset( ASSET_TYPE_MATERIAL, header );
		return stub;
	}
	return material;
}

static XAssetHeader Load_AIType( const char *name );
static XAssetHeader Load_MPType( const char *name );
static XAssetHeader Load_Character( const char *name );
static XAssetHeader Load_XModelAlias( const char *name );
static XAssetHeader Load_ColMapSP( const char *name );
static XAssetHeader Load_ColMapMP( const char *name );
/*
=============
Load_Weapon
=============
*/
static XAssetHeader Load_Weapon( const char *name );

typedef XAssetHeader ( *LoadAssetFunc )( const char *name );
static LoadAssetFunc g_loadAssetFunc[ASSET_TYPE_COUNT] =
{
	Load_XModelPieces,
	Load_PhysPreset,
	Load_PhysConstraints,
	Load_DestructibleDef,
	Load_XAnimParts,
	Load_XModel,
	Load_Material,
	Load_TechniqueSet,
	Load_Image,
	Load_Sound,
	Load_LoadedSound,
	Load_ColMapSP,
	Load_ColMapMP,
	Load_ComMap,
	Load_GameMapSP,
	Load_GameMapMP,
	Load_MapEnts,
	Load_GfxMap,
	Load_LightDef,
	Load_UiMap,
	Load_Font,
	Load_MenuList,
	NULL,
	Load_Localize,
	Load_Weapon,
	Load_SndDriverGlobals,
	Load_Fx,
	Load_ImpactFx,
	Load_AIType,
	Load_MPType,
	Load_Character,
	Load_XModelAlias,
	Load_RawFile,
	Load_StringTable,
	Load_PackIndex,
};

/*
=============
LoadAssetByType
=============
*/
static XAssetHeader LoadAssetByType( XAssetType type, const char *name, int *duplicateCheck, int *alreadyLoaded )
{
	char cleanName[MAX_QPATH];
	CleanAssetName( cleanName, name, sizeof( cleanName ) );
	AssetStackScope scope( cleanName, g_assetNames[type] );

	std::map<std::string, XAssetHeader> *assetMap = &s_linker_assetIndex[type];
	std::map<std::string, XAssetHeader>::iterator it;
	it = assetMap->find( cleanName );
	int found = ( it != assetMap->end() );
	if ( alreadyLoaded )
		*alreadyLoaded = found;

	XAssetHeader *slot;
	if ( found )
	{
		if ( *duplicateCheck == 1 && !IsAssetReferenced( type, name ) )
		{
			*duplicateCheck = 0;
			MarkAssetReferenced( type, name );
		}
		slot = &it->second;
	}
	else
	{
		slot = &(*assetMap)[cleanName];
		const char *storedName = assetMap->find( cleanName )->first.c_str();
		*slot = g_loadAssetFunc[type]( storedName );
		if ( slot->data && slot->data != (void *)1 )
		{
			const char *assetName = DB_GetXAssetHeaderName( type, slot );
			if ( assetName && assetName[0] && _stricmp( assetName, cleanName ) )
				AssetStackScope aliasScope( assetName, g_assetNames[type] );
		}
		if ( *duplicateCheck == 1 )
			MarkAssetReferenced( type, name );
	}
	return *slot;
}

static void AddAssetFileEntry( XAssetType type, const char *name, const char *loadSpec, const char *loadSpecCurGame )
{
	OutputDebugStringA( va( "adding %s\n", name ) );
	if ( g_assetFileEntryCount == ARRAY_COUNT( g_linker_zoneAssetEntries ) )
		Com_Error( ERR_DROP, "More than %i assets in fast file\n", ARRAY_COUNT( g_linker_zoneAssetEntries ) );
	assert( g_assetFileEntryCount < ARRAY_COUNT( g_linker_zoneAssetEntries ) );
	AssetFileEntry *entry = &g_linker_zoneAssetEntries[g_assetFileEntryCount++];
	entry->type = type;
	I_strncpyz( entry->name, name, sizeof( entry->name ) );
	entry->loadSpec = loadSpec;
	entry->loadSpecCurGame = loadSpecCurGame;
}

/*
=============
WriteAudioCsv
=============
*/
static void WriteAudioCsv( const char *zoneName )
{
	std::string curDirectory;
	std::string nextDirectory;
	char filename[1024];

	Com_sprintf( filename, sizeof( filename ), "../zone_source/%s/assetinfo/%s_audio.csv", SEH_GetLanguageName( g_language ), zoneName );
	remove( filename );
	FILE *file = fopen( filename, "wt" );
	if ( !file )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
		if ( g_pauseOnError )
		{
			printf( "\nPress any key to continue.\n" );
			_getch();
		}
		return;
	}

	int codeTotal = 0;
	int soundTotal = 0;
	curDirectory = "";
	int dirMemory = 0;
	int dirCount = 0;

	fprintf( file, "type,name,size(kB),count,unit size(bytes)\n" );

	std::map<std::string, int>::iterator it;
	for ( it = g_sndMemoryMap.begin(); it != g_sndMemoryMap.end(); it++ )
	{
		if ( it->first == "_aliases" )
		{
			fprintf( file, "code,%s,%.1f,%d,%d\n", it->first.c_str(), (double)it->second / 1024.0, (unsigned int)it->second / sizeof( snd_alias_t ), sizeof( snd_alias_t ) );
		}
		else if ( it->first == "_sound files" )
		{
			fprintf( file, "code,%s,%.1f,%d,%d\n", it->first.c_str(), (double)it->second / 1024.0, (unsigned int)it->second / sizeof( SoundFile ), sizeof( SoundFile ) );
		}
		else if ( it->first == "_alias list" )
		{
			fprintf( file, "code,%s,%.1f,%d,%d\n", it->first.c_str(), (double)it->second / 1024.0, (unsigned int)it->second / sizeof( snd_alias_list_t ), sizeof( snd_alias_list_t ) );
		}
		else if ( it->first == "_secondary alias strings" || it->first == "_chain alias strings" || it->first == "_strings" )
		{
			fprintf( file, "code,%s,%.1f,\n", it->first.c_str(), (double)it->second / 1024.0 );
		}
		else
		{
			if ( curDirectory == "" )
				fprintf( file, "code,%s,%.1f,\n\n", "total", (double)codeTotal / 1024.0 );

			nextDirectory = it->first.substr( 0, it->first.rfind( "/" ) + 1 );
			assert( nextDirectory != "" );
			if ( curDirectory != "" && curDirectory != nextDirectory )
			{
				fprintf( file, "sound,%s,%.1f,%d\n\n", curDirectory.c_str(), (double)dirMemory / 1024.0, dirCount );
				dirMemory = 0;
				dirCount = 0;
			}
			curDirectory = nextDirectory;
			dirMemory += it->second;
			dirCount++;
			fprintf( file, "sound,%s,%.1f,\n", it->first.c_str(), (double)it->second / 1024.0 );
			soundTotal += it->second;
			continue;
		}
		codeTotal += it->second;
	}

	fprintf( file, "sound,%s,%.1f,%d\n\n", curDirectory.c_str(), (double)dirMemory / 1024.0, dirCount );
	double rawAudioKb = (double)soundTotal / 1024.0;
	fprintf( file, "sound,%s,%.1f,\n", "total", rawAudioKb );
	soundTotal += codeTotal;
	double totalKb = (double)soundTotal / 1024.0;
	fprintf( file, "total,%s,%.1f,\n", "total", totalKb );
	fclose( file );

	Com_Printf( CON_CHANNEL_DONT_FILTER, "\nSound Memory Usage for %s\n------------------------------------------------------\n", zoneName );
	Com_Printf( CON_CHANNEL_DONT_FILTER, "raw audio: \t%.1f kb\n", rawAudioKb );
	Com_Printf( CON_CHANNEL_DONT_FILTER, "code overhead \t%.1f kb\n", (double)codeTotal / 1024.0 );
	Com_Printf( CON_CHANNEL_DONT_FILTER, "total: \t\t%.1f kb\n", totalKb );
}

static std::map<XModel *, int> g_linker_xmodelUsageMap;

void AddXModelRef( XModel *model )
{
	std::map<XModel *, int>::iterator it = g_linker_xmodelUsageMap.find( model );
	if ( it == g_linker_xmodelUsageMap.end() )
		g_linker_xmodelUsageMap.insert( std::make_pair( model, 1 ) );
	else
		it->second++;
}

void WriteXModelCsv( const char *zoneName )
{
	char filename[1024];
	float fovFactor = 720.0f / (float)tan( 22.5 );

	Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/assetinfo/%s_xmodel.csv", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), zoneName );
	remove( filename );
	FILE *file = fopen( filename, "wt" );
	if ( !file )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
		return;
	}

	fprintf( file, "name,refs,radius,onePixelDist,lodCount,collLod, dist0,verts0,tris0,pixels0,vertsPerPixel0,dist1,verts1,tris1,pixels1,vertsPerPixel1,dist2,verts2,tris2,pixels2,vertsPerPixel2,dist3,verts3,tris3,pixels3,vertsPerPixel3\n" );
	std::map<XModel *, int>::iterator it;
	for ( it = g_linker_xmodelUsageMap.begin(); it != g_linker_xmodelUsageMap.end(); it++ )
	{
		XModel *model = it->first;
		int refs = it->second;
		if ( model )
		{
			float radius = model->radius;
			float onePixelDist = radius * fovFactor;
			int lodCount = XModelGetNumLods( model );
			int collLod = XModelGetCollLod( model );
			if ( lodCount )
			{
				fprintf( file, "%s,%d,%.02f,%.02f,%d,%d", XModelGetName( model ), refs, radius, onePixelDist, lodCount, collLod );
				for ( int lod = 0; lod < lodCount; ++lod )
				{
					const XModelLodInfo *lodInfo = XModelGetLodInfo( model, lod );
					XSurface *surfaces;
					int surfCount = XModelGetSurfaces( model, &surfaces, lod );
					int tris = 0;
					int verts = 0;
					for ( int s = 0; s < surfCount; ++s )
					{
						tris += surfaces[s].triCount;
						verts += surfaces[s].vertCount;
					}
					float pixels = onePixelDist / lodInfo->dist;
					fprintf( file, ",%.02f,%d,%d,%.02f,%.02f", lodInfo->dist, verts, tris, pixels, (double)verts / pixels );
				}
				fprintf( file, "\n" );
			}
		}
	}
	fclose( file );
	g_linker_xmodelUsageMap.clear();
}

static void Linker_SetNoSounds( void )
{
	if ( !g_useNullSound )
	{
		g_useNullSound = true;
		Com_PrintWarning( CON_CHANNEL_SYSTEM, "^3WARNING: -nosounds option has been used, or IW_LINKER_NOSOUNDS=1 has been set. No sounds are going to be written in the fast file!\n" );
	}
}

extern "C" void Error( const char *error, ... )
{
	Com_Error( ERR_DROP, "Error: %s", error );
}

int Material_OpenFile( const char *name, int *file )
{
	char filename[256];
	assert( file );
	if ( Com_sprintf( filename, sizeof( filename ), "%s%s", Linker_GetMaterialDir(), name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long\n", filename );
		return -1;
	}
	return FS_FOpenFileRead( filename, file );
}

static int LoadAssetEntry( XAssetType type, const char *name, int duplicateCheck )
{
	int alreadyLoaded;
	if ( CheckAndMarkLoaded( name, type, &duplicateCheck ) )
	{
		if ( duplicateCheck == 1 )
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate asset: '%s' of type '%s'\n", name, g_assetNames[type] );
		return 0;
	}

	XAssetHeader header = LoadAssetByType( type, name, &duplicateCheck, &alreadyLoaded );
	if ( alreadyLoaded )
	{
		if ( duplicateCheck == 1 )
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate asset: '%s' of type '%s'\n", name, g_assetNames[type] );
		return 0;
	}

	switch ( type )
	{
	case ASSET_TYPE_UI_MAP:
	case ASSET_TYPE_LOCALIZE_ENTRY:
		return 1;
	case ASSET_TYPE_AITYPE:
	case ASSET_TYPE_MPTYPE:
	case ASSET_TYPE_CHARACTER:
	case ASSET_TYPE_XMODELALIAS:
		break;
	default:
		AddAsset( type, header );
		break;
	}

	if ( !header.data )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "\tfailed loading '%s' of type '%s' found in source file '%s'\n", name, g_assetNames[type], g_curSourceFile.c_str() );
		return 0;
	}
	return 1;
}

/*
=============
LoadRumble
=============
*/
static void LoadRumble( const char *name )
{
	char highRumble[64];
	char lowRumble[64];
	char buf[8192];
	int file;

	const char *rumbleHeader = "RUMBLE";
	size_t headerLen = strlen( rumbleHeader );
	const char *path = va( "rumble/%s", name );
	LoadAssetEntry( ASSET_TYPE_RAWFILE, path, 0 );

	int fileLen = FS_FOpenFileByMode( path, &file, FS_READ );
	if ( fileLen < 0 )
		Com_Error( ERR_DROP, "Could not load rumble info file [%s]\n", name );

	FS_Read( buf, headerLen, file );
	buf[headerLen] = 0;
	if ( strncmp( buf, rumbleHeader, headerLen ) )
		Com_Error( ERR_DROP, "File [%s] is not a rumble info file\n", name );

	int bodyLen = fileLen - headerLen;
	if ( bodyLen >= (int)sizeof( buf ) )
		Com_Error( ERR_DROP, "Rumble info file [%s] is to big\n", name );

	FS_Read( buf, bodyLen, file );
	buf[bodyLen] = 0;
	FS_FCloseFile( file );

	if ( !Info_Validate( buf ) )
		Com_Error( ERR_DROP, "Rumble info file [%s] is not valid\n", name );

	const char *val = Info_ValueForKey( buf, "highRumbleFile" );
	I_strncpyz( highRumble, val, sizeof( highRumble ) );
	val = Info_ValueForKey( buf, "lowRumbleFile" );
	I_strncpyz( lowRumble, val, sizeof( lowRumble ) );
	LoadAssetEntry( ASSET_TYPE_RAWFILE, va( "rumble/%s", highRumble ), 0 );
	LoadAssetEntry( ASSET_TYPE_RAWFILE, va( "rumble/%s", lowRumble ), 0 );
}

static XAssetHeader Load_Weapon( const char *name )
{
	char prefix[64];
	XAssetHeader header;

	I_strncpyz( prefix, name, sizeof( prefix ) );
	char *slash = prefix;
	while ( *slash )
	{
		if ( *slash == '/' )
		{
			*slash = 0;
			WeaponDef *weapDef = BG_LoadWeaponDefInternal( prefix, slash + 1 );
			header.weapon = weapDef;
			if ( !weapDef )
				return header;
			for ( int i = 1; i < ARRAY_COUNT( weapDef->szXAnims ); ++i )
			{
				if ( weapDef->szXAnims[i][0] )
					LoadAssetEntry( ASSET_TYPE_XANIMPARTS, weapDef->szXAnims[i], 0 );
			}
			if ( weapDef->fireRumble && weapDef->fireRumble[0] )
				LoadRumble( weapDef->fireRumble );
			if ( weapDef->meleeImpactRumble && weapDef->meleeImpactRumble[0] )
				LoadRumble( weapDef->meleeImpactRumble );
			return header;
		}
		++slash;
	}

	if ( !_stricmp( name, "none" ) )
		header.weapon = BG_LoadDefaultWeaponDef_LoadObj();
	else
		header.weapon = NULL;
	return header;
}

FxEffectDef *FX_Register( const char *name )
{
	int duplicateCheck = 1;
	int alreadyLoaded;
	XAssetHeader header = LoadAssetByType( ASSET_TYPE_FX, name, &duplicateCheck, &alreadyLoaded );
	if ( !alreadyLoaded )
		AddAsset( ASSET_TYPE_FX, header );
	return (FxEffectDef *)header.data;
}

static void LoadScriptVehicleEntity( const SpawnVar *spawnVar )
{
	const char *model;
	const char *destructibleDef;
	const char *vehicleType;
	char vehiclePath[64];

	G_SpawnString( spawnVar, "model", "", &model );
	if ( !model )
		Com_Error( ERR_DROP, "LoadScriptVehicleEntity: no model specified in script_model" );
	if ( Com_IsLegacyXModelName( model ) )
		model += 7;
	LoadAssetEntry( ASSET_TYPE_XMODEL, model, 0 );

	G_SpawnString( spawnVar, "destructibledef", "", &destructibleDef );
	if ( destructibleDef && destructibleDef[0] )
		LoadAssetEntry( ASSET_TYPE_DESTRUCTIBLEDEF, destructibleDef, 0 );

	G_SpawnString( spawnVar, "vehicletype", "", &vehicleType );
	if ( vehicleType && vehicleType[0] )
	{
		sprintf( vehiclePath, "vehicles/%s", vehicleType );
		LoadAssetEntry( ASSET_TYPE_RAWFILE, vehiclePath, 0 );
	}
}

static void LoadScriptModelEntity( const SpawnVar *spawnVar )
{
	const char *model;
	const char *destructibleDef;

	G_SpawnString( spawnVar, "model", "", &model );
	if ( !model )
		Com_Error( ERR_DROP, "LoadScriptModelEntity: no model specified in script_model" );
	if ( Com_IsLegacyXModelName( model ) )
		model += 7;
	G_SpawnString( spawnVar, "destructibledef", "", &destructibleDef );
	if ( destructibleDef && destructibleDef[0] )
		LoadAssetEntry( ASSET_TYPE_DESTRUCTIBLEDEF, destructibleDef, 0 );
	else
		LoadAssetEntry( ASSET_TYPE_XMODEL, model, 0 );
}

static void GScr_LoadScriptsAndAnimsForEntities( const char *weaponPrefix )
{
	SpawnVar spawnVar;
	const char *classname;
	const char *weaponInfo;
	char weaponName[1024];

	G_ResetEntityParsePoint();
	if ( !G_ParseSpawnVars( &spawnVar ) )
		Com_Error( ERR_DROP, "GScr_LoadScriptsAndAnimsForEntities: no entities" );
	while ( G_ParseSpawnVars( &spawnVar ) )
	{
		G_SpawnString( &spawnVar, "classname", "", &classname );
		if ( !_strnicmp( classname, "actor_", 6 ) )
		{
			classname += 6;
			int duplicateCheck = 1;
			LoadAssetByType( ASSET_TYPE_AITYPE, classname, &duplicateCheck );
		}
		else if ( !_stricmp( classname, "misc_mg42" ) || !_stricmp( classname, "misc_turret" ) )
		{
			G_SpawnString( &spawnVar, "weaponinfo", "", &weaponInfo );
			Com_sprintf( weaponName, sizeof( weaponName ), "%s%s", weaponPrefix, weaponInfo );
			LoadAssetEntry( ASSET_TYPE_WEAPON, weaponName, 0 );
		}
		else if ( !I_stricmp( classname, "script_model" ) )
		{
			LoadScriptModelEntity( &spawnVar );
		}
		else if ( !I_stricmp( classname, "script_vehicle" ) )
		{
			LoadScriptVehicleEntity( &spawnVar );
		}
		else if ( !I_stricmp( classname, "info_player_start" ) || !I_stricmp( classname, "info_player_deathmatch" ) )
		{
			ParsePlayerStartOrigin( &spawnVar );
		}
	}
}

static void LoadSkyboxModel( void )
{
	SpawnVar spawnVar;
	const char *skyboxModel;

	G_ResetEntityParsePoint();
	if ( !G_ParseSpawnVars( &spawnVar ) )
		Com_Error( ERR_DROP, "LoadSkyboxModel: no entities" );
	G_SpawnString( &spawnVar, "skyboxmodel", "", &skyboxModel );
	if ( skyboxModel[0] )
		LoadAssetEntry( ASSET_TYPE_XMODEL, skyboxModel, 0 );
}

static void LoadClouds( const char *mapName )
{
	char cloudName[64];
	char nameBuf[64];
	int file;

	strcpy( nameBuf, mapName );
	char *dot = strchr( nameBuf, '.' );
	if ( dot )
		*dot = 0;

	char *base = nameBuf;
	for ( ;; )
	{
		char *slash = strchr( base, '/' );
		char *bslash = strchr( base, '\\' );
		if ( slash )
		{
			base = slash + 1;
			continue;
		}
		if ( !bslash )
			break;
		base = bslash + 1;
	}

	strcpy( cloudName, va( "clouds/%s.cloud", base ) );
	FS_FOpenFileRead( cloudName, &file );
	if ( file )
	{
		FS_FCloseFile( file );
		LoadAssetEntry( ASSET_TYPE_RAWFILE, cloudName, 0 );
	}
}

static XAssetHeader Load_ColMapSP( const char *name )
{
	XAssetHeader header;
	if ( g_clipMapSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_CLIPMAP], name );
		header.clipMap = NULL;
		return header;
	}
	g_clipMapSpecified = true;
	Com_LoadBsp( name );
	CM_LoadMapData_LoadObj( name, true );
	CM_LoadStaticModels();
	DynEnt_LoadEntities();
	CM_InitTraceThreadInfo();
	GScr_LoadScriptsAndAnimsForEntities( "sp/" );
	LoadClouds( name );
	LoadSkyboxModel();
	LoadWaterSimulation();
	LoadAssetEntry( ASSET_TYPE_COMWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GFXWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_MAP_ENTS, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GAMEWORLD_SP, name, 0 );
	Com_UnloadBsp();
	header.clipMap = &cm;
	return header;
}

static XAssetHeader Load_ColMapMP( const char *name )
{
	XAssetHeader header;
	if ( g_clipMapSpecified )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: duplicate %s '%s' specified.\n", g_assetNames[ASSET_TYPE_CLIPMAP_PVS], name );
		header.clipMap = NULL;
		return header;
	}
	g_clipMapSpecified = true;
	Com_LoadBsp( name );
	CM_LoadMapData_LoadObj( name, true );
	CM_LoadStaticModels();
	DynEnt_LoadEntities();
	CM_InitTraceThreadInfo();
	GScr_LoadScriptsAndAnimsForEntities( "mp/" );
	LoadAssetEntry( ASSET_TYPE_COMWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GFXWORLD, name, 0 );
	LoadAssetEntry( ASSET_TYPE_MAP_ENTS, name, 0 );
	LoadAssetEntry( ASSET_TYPE_GAMEWORLD_MP, name, 0 );
	Com_UnloadBsp();
	header.clipMap = &cm;
	return header;
}

/* =========================================================================
   Public Register_* / Precache* / Find* entrypoints
   ========================================================================= */
MapEnts *MapEnts_Register( const char *name )
{
	int duplicateCheck = 1;
	return (MapEnts *)LoadAssetByType( ASSET_TYPE_MAP_ENTS, name, &duplicateCheck ).data;
}

PhysPreset *PhysPresetPrecache( const char *name, void *( *Alloc )( int ) )
{
	int duplicateCheck = 1;
	return (PhysPreset *)LoadAssetByType( ASSET_TYPE_PHYSPRESET, name, &duplicateCheck ).data;
}

PhysConstraints *PhysConstraintsPrecache( const char *name, void *( *Alloc )( int ) )
{
	int duplicateCheck = 1;
	return (PhysConstraints *)LoadAssetByType( ASSET_TYPE_PHYSCONSTRAINTS, name, &duplicateCheck ).data;
}

GfxImage *Image_Register( const char *imageName, unsigned char semantic, int imageTrack )
{
	g_imageSemantic = semantic;
	int duplicateCheck = 1;
	return LoadAssetByType( ASSET_TYPE_IMAGE, imageName, &duplicateCheck ).image;
}

Material *Material_RegisterHandle( const char *name, int imageTrack )
{
	int duplicateCheck = 1;
	Material *material = LoadAssetByType( ASSET_TYPE_MATERIAL, name, &duplicateCheck ).material;
	return Material_EnsureValid( name, material );
}

MaterialTechniqueSet *Material_RegisterTechniqueSet( const char *name )
{
	int alreadyLoaded;
	Material_RecordTechset( name );
	int duplicateCheck = 1;
	XAssetHeader header = LoadAssetByType( ASSET_TYPE_TECHNIQUE_SET, name, &duplicateCheck, &alreadyLoaded );
	if ( !header.data )
		return NULL;
	if ( !alreadyLoaded )
	{
		AddAsset( ASSET_TYPE_TECHNIQUE_SET, header );
		Material_PreloadTechniqueSetOverrides( name );
	}
	return (MaterialTechniqueSet *)header.data;
}

snd_alias_list_t *Com_FindSoundAlias( const char *name )
{
	int duplicateCheck = 1;
	return LoadAssetByType( ASSET_TYPE_SOUND, name, &duplicateCheck ).sound;
}

PhysPreset *PhysPresetRegister( const char *name )
{
	int duplicateCheck = 0;
	LoadAssetEntry( ASSET_TYPE_PHYSPRESET, name, 0 );
	return (PhysPreset *)LoadAssetByType( ASSET_TYPE_PHYSPRESET, name, &duplicateCheck ).data;
}

XModelPieces *XModelPiecesRegister( const char *name )
{
	int duplicateCheck = 0;
	LoadAssetEntry( ASSET_TYPE_XMODELPIECES, name, 0 );
	return (XModelPieces *)LoadAssetByType( ASSET_TYPE_XMODELPIECES, name, &duplicateCheck ).data;
}

XModel *XModelRegister( const char *name )
{
	int duplicateCheck = 0;
	LoadAssetEntry( ASSET_TYPE_XMODEL, name, 0 );
	XModel *model = LoadAssetByType( ASSET_TYPE_XMODEL, name, &duplicateCheck ).model;
	AddXModelRef( model );
	return model;
}

XModel *R_RegisterModel( const char *name )
{
	int duplicateCheck = 0;
	LoadAssetEntry( ASSET_TYPE_XMODEL, name, 0 );
	return LoadAssetByType( ASSET_TYPE_XMODEL, name, &duplicateCheck ).model;
}

GfxLightDef *R_RegisterLightDef( const char *name )
{
	RemoveFromSet( name, s_loadedAssets[ASSET_TYPE_LIGHT_DEF] );
	RemoveFromSet( name, s_linker_ignoreAssetSet[ASSET_TYPE_LIGHT_DEF] );
	RemoveFromSet( name, g_linker_referencedPool[ASSET_TYPE_LIGHT_DEF] );

	if ( !LoadAssetEntry( ASSET_TYPE_LIGHT_DEF, name, 0 ) )
		return NULL;

	std::map<std::string, XAssetHeader> *assetList = &s_linker_assetIndex[ASSET_TYPE_LIGHT_DEF];
	std::map<std::string, XAssetHeader>::iterator assetListIter;
	assetListIter = assetList->find( name );
	assert( assetListIter != assetList->end() );
	XAssetHeader header = assetListIter->second;
	assert( header.lightDef );
	return header.lightDef;
}

/* =========================================================================
   Zone CSV loading, FastFile processing, and Main
   ========================================================================= */
static inline void SkipCsvLine( const char **text )
{
	const char *p = *text;
	for ( char c = *p; c; c = *p )
	{
		++p;
		if ( c == '\n' )
			break;
	}
	*text = p;
}

static bool LoadZoneCsv( const char *filename, bool cleanup, bool printProgress, IgnoreType ignore, bool allowTechSet )
{
	std::string unusedStr;
	char loadSpec[1024];
	char loadSpecCurGame[1024];
	char tempCsvName[1024];
	char subCsvName[1024];
	char assetName[1024];
	char assetType[1024];

	AssetStackScope scope( filename, "csv" );

	FILE *file = fopen( filename, "rb" );
	if ( !file )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "^1ERROR: Could not open '%s'\n", filename );
		return false;
	}

	if ( printProgress && g_verbose )
		printf( "\nBegin %s assets for '%s'...\n", !ignore ? "loading" : "ignoring", filename );

	fseek( file, 0, SEEK_END );
	int fileSize = ftell( file );
	fseek( file, 0, SEEK_SET );
	char *buf = (char *)malloc( fileSize + 1 );
	fread( buf, 1, fileSize, file );
	buf[fileSize] = 0;
	fclose( file );

	const char *p = buf;
	FILE *outFile = NULL;
	int startCount = g_assetFileEntryCount;

	for ( ;; )
	{
		ParseCsvToken( assetType, &p );
		if ( !assetType[0] )
			break;
		ParseCsvToken( assetName, &p );
		if ( !assetName[0] )
			break;

		int i;
		for ( i = 0; i < ASSET_TYPE_COUNT; ++i )
		{
			if ( !strcmp( assetType, g_assetNames[i] ) )
			{
				if ( allowTechSet || i != ASSET_TYPE_TECHNIQUE_SET )
				{
					switch ( i )
					{
					case ASSET_TYPE_TECHNIQUE_SET:
						AddAssetFileEntry( ASSET_TYPE_TECHNIQUE_SET, assetName, "", "" );
						break;
					case ASSET_TYPE_SOUND:
						ParseCsvToken( loadSpec, &p );
						ParseCsvToken( loadSpecCurGame, &p );
						AddAssetFileEntry( ASSET_TYPE_SOUND, assetName, loadSpec, loadSpecCurGame );
						break;
					default:
						AddAssetFileEntry( (XAssetType)i, assetName, "", "" );
						break;
					}
				}
				goto nextLine;
			}
		}

		if ( !strcmp( assetType, "include" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_INCLUDE, assetName, "", "" );
		else if ( !strcmp( assetType, "include_xenon" ) || !strcmp( assetType, "include_ps3" ) || !strcmp( assetType, "include_wii" ) )
			;
		else if ( !strcmp( assetType, "include_pc" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_INCLUDE, assetName, "", "" );
		else if ( !strcmp( assetType, "include_console" ) )
			;
		else if ( !strcmp( assetType, "ignore" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_IGNORE, assetName, "", "" );
		else if ( !strcmp( assetType, "ignore_full" ) )
			AddAssetFileEntry( (XAssetType)ASSET_TYPE_CSV_IGNORE, assetName, "", "" );
		else if ( strncmp( assetType, "//", 2 ) && strncmp( assetType, "#", 1 ) && i == ASSET_TYPE_COUNT )
			Com_PrintWarning( CON_CHANNEL_SYSTEM, "WARNING: bad type '%s'.\n", assetType );

nextLine:
		SkipCsvLine( &p );
	}

	if ( cleanup )
	{
		assert( ignore == IGNORE_NO );
		Com_sprintf( tempCsvName, sizeof( tempCsvName ), "../zone_source/_internal%p.csv", timeGetTime() );
		remove( tempCsvName );
		outFile = fopen( tempCsvName, "wt" );
	}

	for ( int i = startCount; i < g_assetFileEntryCount; ++i )
	{
		AssetFileEntry *entry = &g_linker_zoneAssetEntries[i];
		XAssetType type = entry->type;
		g_curAssetName = entry->name;
		g_curSourceFile = filename;

		switch ( type )
		{
		case ASSET_TYPE_SOUND:
			if ( !ignore )
			{
				if ( outFile )
				{
					fprintf( outFile, "%s,%s,%s,%s%s\n",
						g_assetNames[ASSET_TYPE_SOUND],
						entry->name,
						entry->loadSpec.c_str(),
						entry->loadSpecCurGame.c_str(),
						entry->loadSpecCurGame.length() ? "" : "," );
				}
				Com_InitSoundAlias();
				Com_Printf( CON_CHANNEL_SYSTEM, "Loading sound aliases for '%s'...\n", entry->name );
				Com_sprintf( assetName, sizeof( assetName ), "%s.csv", entry->name );
				Com_LoadSoundAliasFile( entry->loadSpec.c_str(), entry->loadSpecCurGame.c_str(), assetName );

				snd_alias_list_t allAliases;
				SndAliasFileList fileList;
				Com_MakeSoundAliasesPermanent( &allAliases, &fileList );
				DB_ResetTempStream();
				Hunk_ClearTempMemory();
				Com_LoadSoundAliasSounds( &fileList );

				const char *curName = NULL;
				snd_alias_list_t *curList = NULL;
				for ( int j = 0; j < allAliases.count; ++j )
				{
					snd_alias_t *alias = &allAliases.head[j];
					if ( !curName || I_stricmp( curName, alias->aliasName ) )
					{
						curName = alias->aliasName;
						curList = (snd_alias_list_t *)DB_AllocStream( sizeof( snd_alias_list_t ) );
						curList->aliasName = curName;
						curList->head = alias;

						char cleanAlias[MAX_QPATH];
						CleanAssetName( cleanAlias, curName, sizeof( cleanAlias ) );
						s_linker_assetIndex[ASSET_TYPE_SOUND][cleanAlias].sound = curList;

						XAssetHeader header;
						header.sound = curList;
						AddAsset( ASSET_TYPE_SOUND, header );
					}
					curList->count++;
				}
				Com_Printf( CON_CHANNEL_SYSTEM, "Done.\n" );
			}
			break;

		case ASSET_TYPE_CSV_INCLUDE:
			if ( Com_sprintf( subCsvName, sizeof( subCsvName ), "../%s/%s.csv", "zone_source", entry->name ) < 0 )
				Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", subCsvName );
			else
				LoadZoneCsv( subCsvName, false, true, ignore, true );
			if ( outFile )
				fprintf( outFile, "include,%s\n", entry->name );
			break;

		case ASSET_TYPE_CSV_IGNORE:
			if ( !ignore )
			{
				allowTechSet =
					!I_stricmp( entry->name, "code_post_gfx" ) ||
					!I_stricmp( entry->name, "code_post_gfx_mp" ) ||
					!I_stricmp( entry->name, "common" ) ||
					!I_stricmp( entry->name, "common_mp" ) ||
					!I_stricmp( entry->name, "patch_ignore" ) ||
					!I_stricmp( entry->name, "patch_mp_ignore" );
				if ( Com_sprintf( subCsvName, sizeof( subCsvName ), "../zone_source/%s/assetlist/%s.csv", SEH_GetLanguageName( g_language ), entry->name ) < 0 )
					Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", subCsvName );
				else
					LoadZoneCsv( subCsvName, false, true, IGNORE_FULL, allowTechSet );
				if ( outFile )
					fprintf( outFile, "ignore,%s\n", entry->name );
			}
			break;

		default:
			g_imageSemantic = 0;
			switch ( ignore )
			{
			case IGNORE_NO:
				if ( LoadAssetEntry( type, entry->name, 0 ) && outFile )
					fprintf( outFile, "%s,%s\n", g_assetNames[type], entry->name );
				break;
			case IGNORE_FULL:
				MarkAssetIgnored( type, entry->name );
			case IGNORE_INCLUDE:
				{
					int duplicateCheck = 1;
					CheckAndMarkLoaded( entry->name, type, &duplicateCheck );
				}
				break;
			}
			break;
		}
	}

	if ( outFile )
	{
		fclose( outFile );
		remove( filename );
		rename( tempCsvName, filename );
		remove( tempCsvName );
	}
	g_assetFileEntryCount = startCount;
	free( buf );
	if ( printProgress && g_verbose )
		printf( "End %s assets for '%s'.\n\n", !ignore ? "loading" : "ignoring", filename );
	return true;
}

/*
=============
ProcessFastFile
=============
*/
static void ProcessFastFile( const char *zoneName )
{
	XBlock blocks[MAX_XFILE_COUNT];
	char outDir[1024];
	char csvName[1024];

	Com_Printf( CON_CHANNEL_SYSTEM, "Linker_ProcessFile %s\n", zoneName );
	if ( Com_sprintf( csvName, sizeof( csvName ), "../%s/%s.csv", "zone_source", zoneName ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", csvName );
		return;
	}

	g_zoneName = zoneName;
	ResetLinker( zoneName );
	DB_InitTempStreamSave();
	PrintProgress( va( "[ver. %i] process", LINKER_FASTFILE_VERSION ) );
	g_isLevelFastFile = IsLevelFastFile( zoneName );
	if ( !LoadZoneCsv( csvName, g_cleanup, true, IGNORE_NO, true ) )
	{
		DB_ShutdownTempStreamSave();
		CleanupFastFile();
		return;
	}

	AddErrorRawfile( zoneName );
	StubIgnoredAssets();
	PrintProgress( "link" );
	Com_Printf( CON_CHANNEL_SYSTEM, "Adding %d assets...\n", g_assetCount );
	DB_BeginSaveXAssets( g_assetList, g_assetCount );
	DB_ShutdownTempStreamSave();

	if ( Com_sprintf( outDir, sizeof( outDir ), ".." ) < 0 )
	{
		CleanupFastFile();
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", outDir );
		return;
	}

	PrintProgress( "compress" );
	DB_EndSaveXAssets( blocks );
	WriteAssetList();
	WriteXModelCsv( zoneName );
	CleanupFastFile();

	bool doAuth;
	if ( g_authSpecified )
		doAuth = g_authEnabled;
	else
		doAuth = false;
	if ( doAuth )
		PrintProgress( "save/sign" );
	else
		PrintProgress( "save" );
	DB_WriteFastFile( blocks, outDir, zoneName, doAuth );
	g_progressPrinted = false;
}

/*
=============
Linker_Main
=============
*/
int Linker_Main( int argc, const char **argv )
{
	char filename[1024];
	char dlcDir[260];
	bool initialized = false;
	bool isDlc = false;

	printf( "args:" );
	for ( int i = 1; i < argc; ++i )
		printf( " %s", argv[i] );
	printf( "\n" );

	g_modDir[0] = 0;
	g_authEnabled = false;
	g_authSpecified = false;

	for ( int i = 1; i < argc; ++i )
	{
		if ( !_stricmp( argv[i], "-verbose" ) )
		{
			g_verbose = true;
		}
		else if ( !_stricmp( argv[i], "-auth" ) )
		{
			g_authSpecified = true;
			g_authEnabled = true;
		}
		else if ( !_stricmp( argv[i], "-noauth" ) )
		{
			g_authSpecified = true;
			g_authEnabled = false;
		}
		else if ( !_stricmp( argv[i], "-cleanup" ) )
		{
			g_cleanup = true;
		}
		else if ( !_stricmp( argv[i], "-summary" ) )
		{
			g_printSummary = true;
		}
		else if ( !_stricmp( argv[i], "-wii_summary" ) )
		{
			g_wiiSummary = true;
		}
		else if ( !_stricmp( argv[i], "-nosummary" ) )
		{
			g_printSummary = false;
		}
		else if ( !_stricmp( argv[i], "-nopause" ) )
		{
			g_pauseOnError = false;
		}
		else if ( !_stricmp( argv[i], "-compress" ) )
		{
			g_compress = true;
		}
		else if ( !_stricmp( argv[i], "-language" ) )
		{
			++i;
			if ( !SEH_GetLanguageIndexForName( argv[i], &g_language ) )
				Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: unknown language '%s'\n", argv[i] );
		}
		else if ( !_stricmp( argv[i], "-moddir" ) )
		{
			++i;
			strcpy( g_modDir, argv[i] );
		}
		else if ( !_stricmp( argv[i], "-mapEntsFileName" ) )
		{
			++i;
			Linker_SetMapEntsFileName( argv[i] );
		}
		else if ( !_stricmp( argv[i], "-nofiltercolor" ) )
		{
			g_filterColor = false;
		}
		else if ( !_stricmp( argv[i], "-sndmemoryusage" ) )
		{
			g_sndMemoryUsage = true;
		}
		else if ( !_stricmp( argv[i], "-dlc" ) )
		{
			++i;
			isDlc = true;
			Com_sprintf( dlcDir, sizeof( dlcDir ), "../%s/zone_source/%s/%s", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), argv[i] );
			FS_LoadShippedFileList( dlcDir );
		}
		else if ( !_stricmp( argv[i], "-lightgriddebugheights" ) )
		{
			g_lightgridDebugHeights = true;
		}
		else if ( !_stricmp( argv[i], "-techsetinfo" ) )
		{
			g_techsetInfo = true;
		}
		else if ( !_stricmp( argv[i], "-nosounds" ) )
		{
			Linker_SetNoSounds();
		}
		else
		{
			assert( g_fileListCount < ARRAY_COUNT( g_fileList ) );
			I_strncpyz( g_fileList[g_fileListCount], argv[i], sizeof( g_fileList[0] ) );
			g_fileListCount++;
		}
	}

	const char *envNoSounds = getenv( "IW_LINKER_NOSOUNDS" );
	if ( envNoSounds && !strcmp( envNoSounds, "1" ) )
		Linker_SetNoSounds();

	if ( !g_fileListCount )
		return 1;

	Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ) );
	Sys_Mkdir( filename );
	Com_sprintf( filename, sizeof( filename ), "../zone_source/%s/assetlist", SEH_GetLanguageName( g_language ) );
	Sys_Mkdir( filename );
	Com_sprintf( filename, sizeof( filename ), "../zone_source/%s/assetinfo", SEH_GetLanguageName( g_language ) );
	Sys_Mkdir( filename );
	if ( isDlc )
	{
		Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/external_files", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ) );
		Sys_Mkdir( filename );
	}
	Com_sprintf( filename, sizeof( filename ), "../zone_source/%s/assetinfo/%s_total.csv", SEH_GetLanguageName( g_language ), g_fileList[g_fileListCount - 1] );
	remove( filename );

	if ( g_fileListCount > 1 )
	{
		g_globalAssetInfoFile = fopen( filename, "wt" );
		if ( !g_globalAssetInfoFile )
		{
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
			if ( g_pauseOnError )
			{
				printf( "\nPress any key to continue.\n" );
				_getch();
			}
			return 1;
		}
	}

	for ( int i = 0; i < g_fileListCount; ++i )
	{
		if ( isDlc )
		{
			Com_sprintf( filename, sizeof( filename ), "../%s/zone_source/%s/external_files/%s.txt", Linker_GetBaseDir(), SEH_GetLanguageName( g_language ), g_fileList[i] );
			remove( filename );
			FS_OpenFileLog( filename );
		}

		Com_sprintf( filename, sizeof( filename ), "../zone_source/%s/assetlist/%s.csv", SEH_GetLanguageName( g_language ), g_fileList[i] );
		remove( filename );
		g_assetFile = fopen( filename, "wt" );
		if ( !g_assetFile )
		{
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
			if ( g_pauseOnError )
			{
				printf( "\nPress any key to continue.\n" );
				_getch();
			}
			continue;
		}

		Com_sprintf( filename, sizeof( filename ), "../zone_source/%s/assetinfo/%s.csv", SEH_GetLanguageName( g_language ), g_fileList[i] );
		remove( filename );
		g_assetInfoFile = fopen( filename, "wt" );
		if ( !g_assetInfoFile )
		{
			Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: could not open '%s'\n", filename );
			assert( g_assetFile );
			fclose( g_assetFile );
			if ( g_pauseOnError )
			{
				printf( "\nPress any key to continue.\n" );
				_getch();
			}
			continue;
		}

		if ( !initialized )
		{
			initialized = true;
			InitLinker();
		}

		Com_Printf( CON_CHANNEL_DONT_FILTER, "Fastfile %i of %i, \"%s\": ", i + 1, g_fileListCount, g_fileList[i] );
		if ( g_verbose )
			Com_Printf( CON_CHANNEL_DONT_FILTER, "\n" );
		ProcessFastFile( g_fileList[i] );
		if ( !g_verbose )
			Com_Printf( CON_CHANNEL_DONT_FILTER, "done.\n" );

		if ( isDlc )
			FS_CloseFileLog();

		assert( g_assetFile );
		fclose( g_assetFile );
		g_assetFile = NULL;
		assert( g_assetInfoFile );
		fclose( g_assetInfoFile );
		g_assetInfoFile = NULL;

		if ( g_sndMemoryUsage )
			WriteAudioCsv( g_fileList[i] );
	}

	if ( g_globalAssetInfoFile )
	{
		fclose( g_globalAssetInfoFile );
		g_globalAssetInfoFile = NULL;
	}

	if ( initialized )
	{
		DB_FreeStreamMemory();
		SE_ShutDown();
		Com_FreeHunkMemory();
	}

	return 0;
}

int main( int argc, const char **argv )
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	g_argc = argc;
	g_argv = argv;
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
	GetConsoleScreenBufferInfo( hConsole, &info );
	g_defaultConsoleAttr = info.wAttributes;
	int result = Linker_Main( argc, argv );
	if ( g_printSummary && g_verbose )
		PrintSummary();
	return result;
}

static XAssetHeader Load_CsvSubType( XAssetType type, const char *name )
{
	char filename[1024];
	XAssetHeader header;
	if ( Com_sprintf( filename, sizeof( filename ), "../raw/%s/%s.csv", g_assetNames[type], name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: filename '%s' too long.\n", filename );
		header.data = NULL;
		return header;
	}
	header.data = (void *)LoadZoneCsv( filename, false, false, IGNORE_NO, true );
	return header;
}

static XAssetHeader Load_AIType( const char *name )      { return Load_CsvSubType( ASSET_TYPE_AITYPE, name ); }
static XAssetHeader Load_MPType( const char *name )      { return Load_CsvSubType( ASSET_TYPE_MPTYPE, name ); }
static XAssetHeader Load_Character( const char *name )   { return Load_CsvSubType( ASSET_TYPE_CHARACTER, name ); }
static XAssetHeader Load_XModelAlias( const char *name ) { return Load_CsvSubType( ASSET_TYPE_XMODELALIAS, name ); }

/*
=============
Linker_ReportInvalidParam
=============
*/
// Dead-code reconstruction (not original source)
void Linker_ReportInvalidParam()
{
	_invalid_parameter_noinfo();
}

/*
=============
Linker_AllocRawBytes
=============
*/
// Dead-code reconstruction (not original source)
void *Linker_AllocRawBytes( size_t bytes )
{
	return ::operator new( bytes );
}

/*
=============
Linker_RethrowActiveException
=============
*/
// Dead-code reconstruction (not original source)
void Linker_RethrowActiveException()
{
	throw;
}

/*
=============
Linker_CopyExceptionObject
=============
*/
// Dead-code reconstruction (not original source)
std::exception Linker_CopyExceptionObject( const std::exception *exc )
{
	if ( !exc )
		_invalid_parameter_noinfo();
	return *exc;
}

/*
=============
Linker_ReportStringRangeError
=============
*/
// Dead-code reconstruction (not original source)
void Linker_ReportStringRangeError()
{
	std::_String_base::_Xran();
}

// Dead-code reconstruction (not original source)
struct LinkerZoneStageGuard
{
	int *stageSlot;
	int prevStage;

	explicit LinkerZoneStageGuard( int *target, int nextStage )
		: stageSlot( target ), prevStage( target ? *target : 0 )
	{
		if ( stageSlot )
			*stageSlot = nextStage;
	}

	~LinkerZoneStageGuard()
	{
		if ( stageSlot )
			*stageSlot = prevStage;
	}
};

/*
=============
Linker_TryInvokeZoneStage
=============
*/
// Dead-code reconstruction (not original source)
int Linker_TryInvokeZoneStage( int *stageSlot, int (*handler)( int ), int stageId )
{
	try
	{
		LinkerZoneStageGuard guard( stageSlot, stageId + 1 );
		int status = handler( stageId );
		return status ? status + 1 : 0;
	}
	catch ( ... )
	{
		return -1;
	}
}

// Dead-code reconstruction (not original source)
struct LinkerAssetTypeGuard
{
	XAssetType *typeSlot;
	XAssetType prevType;

	explicit LinkerAssetTypeGuard( XAssetType *target, XAssetType nextType )
		: typeSlot( target ), prevType( target ? *target : ASSET_TYPE_XMODELPIECES )
	{
		if ( typeSlot )
			*typeSlot = nextType;
	}

	~LinkerAssetTypeGuard()
	{
		if ( typeSlot )
			*typeSlot = prevType;
	}
};

// Dead-code reconstruction (not original source)
struct LinkerZoneFlagGuard
{
	unsigned int *flags;
	unsigned int addedMask;

	explicit LinkerZoneFlagGuard( unsigned int *target, unsigned int mask )
		: flags( target ), addedMask( mask )
	{
		if ( flags )
			*flags |= mask;
	}

	~LinkerZoneFlagGuard()
	{
		if ( flags )
			*flags &= ~addedMask;
	}
};

/*
=============
Linker_RunAssetPassWithFlags
=============
*/
// Dead-code reconstruction (not original source)
int Linker_RunAssetPassWithFlags( XAssetType *typeSlot, unsigned int *flagSlot, XAssetType assetType, int (*passFn)( XAssetType, unsigned int ) )
{
	LinkerAssetTypeGuard typeGuard( typeSlot, assetType );
	int preStatus = passFn( assetType, flagSlot ? *flagSlot : 0u );
	if ( preStatus < 0 )
		return preStatus;
	LinkerZoneFlagGuard flagGuard( flagSlot, 0x26u );
	int postStatus = passFn( assetType, flagSlot ? *flagSlot : 0u );
	return postStatus + ( typeSlot ? (int)*typeSlot : 0 );
}
