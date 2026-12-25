/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_memory.h"
#include "../universal/com_files.h"
#include "../universal/file_system.h"
#include "../qcommon/qfiles.h"
#include "com_bsp_api.h"

#define OLDEST_BSP_VERSION 6
#define BSP_VERSION_LEGACY_LUMP_MAX 18
#define BSP_VERSION_LEGACY_LIGHTS_V14 14
#define BSP_VERSION_LEGACY_LIGHTS_V16 16
#define BSP_VERSION_CURRENT_MAX 31
#define BSP_LEGACY_HEADER_SIZE 8
#define BSP_CHUNK_HEADER_SIZE 12
#define BSP_FS_SEEK_CUR 0
#define BSP_FS_SEEK_SET 2

unsigned int Com_BlockChecksumKey32( const void *data, unsigned int length, unsigned int initialCrc );
void Com_GetBspFilename( char *filename, int size, const char *mapname );

struct ComBspGlob
{
	char name[MAX_QPATH];
	BspHeader *header;
	unsigned int fileSize;
	unsigned int checksum;
	LumpType loadedLumpType;
	const void *loadedLumpData;
};

ComBspGlob comBspGlob;

static unsigned int s_lumpCountForVersion[13] =
{
	41, 41, 42, 43, 43, 43, 43, 44, 44, 44, 46, 46, 47
};

bool Com_IsBspLoaded( void )
{
	return comBspGlob.header != NULL;
}

static unsigned int Com_GetBspLumpCountForVersion( int version )
{
	assertRange( version, OLDEST_BSP_VERSION, 18 );
	return s_lumpCountForVersion[version - OLDEST_BSP_VERSION];
}

static const void *Com_ValidateBspLumpData( LumpType type, unsigned int offset, unsigned int length, unsigned int elemSize, unsigned int *count )
{
	assert( count );
	if ( !length )
	{
		*count = 0;
		return NULL;
	}
	if ( offset + length > comBspGlob.fileSize )
		Com_Error( ERR_DROP, "LoadMap: lump %i extends past end of file", type );
	*count = length / elemSize;
	if ( *count * elemSize != length )
		Com_Error( ERR_DROP, "LoadMap: lump %i has funny size", type );
	return (const unsigned char *)comBspGlob.header + offset;
}

/*
=============
Com_IsLegacyBspVersion
=============
*/
// Dead-code reconstruction (not original source)
bool Com_IsLegacyBspVersion( unsigned int version )
{
	return version >= OLDEST_BSP_VERSION && version <= 18u;
}

/*
=============
Com_GetBspLump
=============
*/
const void *Com_GetBspLump( LumpType type, unsigned int elemSize, unsigned int *count )
{
	assert( Com_IsBspLoaded() );
	if ( comBspGlob.header->version <= BSP_VERSION_LEGACY_LUMP_MAX )
	{
		if ( (unsigned int)type >= Com_GetBspLumpCountForVersion( comBspGlob.header->version ) )
		{
			*count = 0;
			return NULL;
		}
		const dheader_t *oldHeader = (const dheader_t *)comBspGlob.header;
		return Com_ValidateBspLumpData( type, oldHeader->lumps[type].fileofs, oldHeader->lumps[type].filelen, elemSize, count );
	}
	else
	{
		unsigned int chunkCount = comBspGlob.header->chunkCount;
		unsigned int offset = sizeof( BspLump ) * chunkCount + BSP_CHUNK_HEADER_SIZE;
		for ( unsigned int i = 0; i < chunkCount; ++i )
		{
			const BspLump *chunk = &comBspGlob.header->chunks[i];
			if ( chunk->type == type )
				return Com_ValidateBspLumpData( type, offset, chunk->length, elemSize, count );
			offset += (chunk->length + 3) & ~3;
		}
	}
	*count = 0;
	return NULL;
}

static const void *Com_ReadLumpOutOfBspAtOffset( int h, LumpType type, unsigned int offset, unsigned int length, unsigned int elemSize, unsigned int *count )
{
	if ( !length )
		return NULL;
	if ( length % elemSize )
		Com_Error( ERR_DROP, "LoadMap: lump %i has funny size", type );
	FS_Seek( h, offset, BSP_FS_SEEK_SET );
	void *data = Hunk_AllocateTempMemoryHighInternal( length );
	if ( (unsigned int)FS_Read( data, length, h ) != length )
		return NULL;
	*count = length / elemSize;
	return data;
}

/*
=============
Com_ReadLumpOutOfBsp
=============
*/
static const void *Com_ReadLumpOutOfBsp( int h, LumpType type, unsigned int elemSize, unsigned int *count )
{
	unsigned int ident;
	unsigned int version;
	unsigned int chunkCount;
	BspLump chunk;
	lump_t oldLump;

	*count = 0;
	if ( FS_Read( &ident, sizeof( ident ), h ) != sizeof( ident ) || ident != BSP_IDENT )
		return NULL;
	if ( FS_Read( &version, sizeof( version ), h ) != sizeof( version ) )
		return NULL;

	if ( version <= BSP_VERSION_LEGACY_LUMP_MAX )
	{
		if ( (unsigned int)type >= Com_GetBspLumpCountForVersion( version ) )
			return NULL;
		FS_Seek( h, sizeof( lump_t ) * type, BSP_FS_SEEK_CUR );
		if ( FS_Read( &oldLump, sizeof( oldLump ), h ) != sizeof( oldLump ) )
			return NULL;
		return Com_ReadLumpOutOfBspAtOffset( h, type, oldLump.fileofs, oldLump.filelen, elemSize, count );
	}
	else
	{
		if ( FS_Read( &chunkCount, sizeof( chunkCount ), h ) != sizeof( chunkCount ) )
			return NULL;
		unsigned int offset = sizeof( BspLump ) * chunkCount + BSP_CHUNK_HEADER_SIZE;
		for ( unsigned int i = 0; i < chunkCount; ++i )
		{
			if ( FS_Read( &chunk, sizeof( chunk ), h ) != sizeof( chunk ) )
				return NULL;
			if ( chunk.type == type )
				return Com_ReadLumpOutOfBspAtOffset( h, type, offset, chunk.length, elemSize, count );
			offset += (chunk.length + 3) & ~3;
		}
	}
	return NULL;
}

/*
=============
Com_LoadBspLump
=============
*/
const void *Com_LoadBspLump( const char *mapname, LumpType type, unsigned int elemSize, unsigned int *count )
{
	char filename[256];
	int h;

	sanityCheck( comBspGlob.loadedLumpData == NULL );
	if ( Com_IsBspLoaded() )
	{
		comBspGlob.loadedLumpData = Com_GetBspLump( type, elemSize, count );
	}
	else
	{
		Com_GetBspFilename( filename, sizeof( filename ), mapname );
		if ( FS_FOpenFileRead( filename, &h ) < 0 )
		{
			*count = 0;
			return NULL;
		}
		comBspGlob.loadedLumpData = Com_ReadLumpOutOfBsp( h, type, elemSize, count );
		FS_FCloseFile( h );
	}
	comBspGlob.loadedLumpType = type;
	return comBspGlob.loadedLumpData;
}

void Com_UnloadBspLump( LumpType type )
{
	sanityCheck( comBspGlob.loadedLumpData != NULL );
	sanityCheckMsg( comBspGlob.loadedLumpType == type, "%i, %i", comBspGlob.loadedLumpType, type );
	if ( !Com_IsBspLoaded() )
		Hunk_ClearTempMemoryHigh();
	comBspGlob.loadedLumpData = NULL;
}

bool Com_BspHasLump( LumpType type )
{
	unsigned int count;
	Com_GetBspLump( type, 1, &count );
	return count != 0;
}

unsigned int Com_GetBspVersion( void )
{
	assert( Com_IsBspLoaded() );
	return comBspGlob.header->version;
}

static bool Com_CheckVersionLumpCountError( int version )
{
	assertRange( version, OLDEST_BSP_VERSION, 31 );
	if ( comBspGlob.header->version <= BSP_VERSION_LEGACY_LUMP_MAX )
	{
		if ( comBspGlob.fileSize < sizeof( lump_t ) * Com_GetBspLumpCountForVersion( version ) + BSP_LEGACY_HEADER_SIZE )
			return true;
	}
	else
	{
		if ( comBspGlob.fileSize < sizeof( BspLump ) * comBspGlob.header->chunkCount + BSP_CHUNK_HEADER_SIZE )
			return true;
	}
	return false;
}

void Com_LoadBsp( const char *filename )
{
	int h;

	assert( filename );
	assert( !Com_IsBspLoaded() );
	assert( comBspGlob.loadedLumpData == NULL );

	comBspGlob.fileSize = FS_FOpenFileRead( filename, &h );
	if ( !h )
		Com_Error( ERR_DROP, va( "EXE_ERR_COULDNT_LOAD%s", filename ) );

	comBspGlob.header = (BspHeader *)Z_MallocGarbageInternal( comBspGlob.fileSize );
	int bytesRead = FS_Read( comBspGlob.header, comBspGlob.fileSize, h );
	FS_FCloseFile( h );
	if ( (unsigned int)bytesRead != comBspGlob.fileSize )
	{
		Z_FreeInternal( comBspGlob.header );
		Com_Error( ERR_DROP, va( "EXE_ERR_COULDNT_LOAD%s", filename ) );
	}

	comBspGlob.checksum = Com_BlockChecksumKey32( comBspGlob.header, comBspGlob.fileSize, 0 );
	if ( comBspGlob.header->ident != BSP_IDENT || comBspGlob.header->version < OLDEST_BSP_VERSION || comBspGlob.header->version > BSP_VERSION_CURRENT_MAX || Com_CheckVersionLumpCountError( comBspGlob.header->version ) )
	{
		Z_FreeInternal( comBspGlob.header );
		comBspGlob.header = NULL;
		Com_Error( ERR_DROP, va( "EXE_ERR_WRONG_MAP_VERSION_NUM%s", filename ) );
	}

	unsigned int len = strlen( filename );
	assertWithInt( len < ARRAY_COUNT( comBspGlob.name ), len );
	memcpy( comBspGlob.name, filename, len + 1 );
}

void Com_UnloadBsp( void )
{
	assert( Com_IsBspLoaded() );
	assert( comBspGlob.loadedLumpData == NULL );
	Z_FreeInternal( comBspGlob.header );
	comBspGlob.header = NULL;
	comBspGlob.name[0] = '\0';
}

const char *Com_EntityString( int *numEntityChars )
{
	unsigned int count;
	assert( Com_IsBspLoaded() );
	const char *str = (const char *)Com_GetBspLump( LUMP_ENTITIES, 1, &count );
	if ( numEntityChars )
		*numEntityChars = count;
	return str;
}

static const char *Com_GetLightDefName( const char *defName, const ComPrimaryLight *primaryLights, unsigned int primaryLightCount )
{
	for ( unsigned int i = 0; i < primaryLightCount; ++i )
	{
		const char *existing = primaryLights[i].defName;
		if ( existing && !strcmp( defName, existing ) )
			return existing;
	}
	unsigned int len = strlen( defName ) + 1;
	char *copy = (char *)Hunk_AllocAlignInternal( len, 1 );
	memcpy( copy, defName, len );
	return copy;
}

static int __cdecl Com_BurnableCellSort( const void *va, const void *vb )
{
	const ComBurnableCell *a = (const ComBurnableCell *)va;
	const ComBurnableCell *b = (const ComBurnableCell *)vb;

	if ( a->y < b->y )
		return -1;
	if ( a->y > b->y )
		return 1;
	if ( a->x < b->x )
		return -1;
	if ( a->x > b->x )
		return 1;
	return 0;
}

static inline void Byte4CopyBgraToVertexColor( const unsigned char *rgbaFrom, unsigned char *nativeTo )
{
	*(unsigned int *)nativeTo = (rgbaFrom[3] << 24) | (rgbaFrom[2] << 16) | (rgbaFrom[1] << 8) | rgbaFrom[0];
}

void Com_LoadWaterData( void )
{
	unsigned int count;

	if ( comBspGlob.header->version < 27 )
		return;

	const DiskWaterHeader *diskHeader = (const DiskWaterHeader *)Com_GetBspLump( LUMP_WATERHEADER, sizeof( DiskWaterHeader ), &count );
	if ( !count )
	{
		comWorld.numWaterCells = 0;
		comWorld.waterCells = NULL;
		comWorld.waterHeader.minx = 0;
		comWorld.waterHeader.maxx = 0;
		comWorld.waterHeader.miny = 0;
		comWorld.waterHeader.maxy = 0;
		return;
	}

	comWorld.waterHeader.minx = diskHeader->minx;
	comWorld.waterHeader.maxx = diskHeader->maxx;
	comWorld.waterHeader.miny = diskHeader->miny;
	comWorld.waterHeader.maxy = diskHeader->maxy;

	const DiskWaterCell *diskCells = (const DiskWaterCell *)Com_GetBspLump( LUMP_WATERCELLS, sizeof( DiskWaterCell ), &count );
	comWorld.numWaterCells = count;
	comWorld.waterCells = (ComWaterCell *)Hunk_AllocInternal( sizeof( ComWaterCell ) * count );

	for ( unsigned int n = 0; n < count; ++n )
	{
		ComWaterCell *out = &comWorld.waterCells[n];
		const DiskWaterCell *in = &diskCells[n];
		out->flooroffset = in->flooroffset;
		out->waterheight = in->waterheight;
		out->shoredist = in->shoreDist;
		Byte4CopyBgraToVertexColor( in->color, out->color );
	}
}

static void Com_PackBurnableSample( const DiskBurnableSample *in, unsigned char *out )
{
	*out = in->state;
}

void Com_LoadBurnableData( void )
{
	unsigned int count;
	unsigned int blockCount;

	if ( comBspGlob.header->version < 24 )
		return;

	const DiskBurnableHeader *diskHeader = (const DiskBurnableHeader *)Com_GetBspLump( LUMP_BURNABLEHEADER, sizeof( DiskBurnableHeader ), &count );
	if ( !count )
	{
		comWorld.numBurnableCells = 0;
		comWorld.burnableCells = NULL;
		comWorld.burnableHeader.minx = 0;
		comWorld.burnableHeader.maxx = 0;
		comWorld.burnableHeader.miny = 0;
		comWorld.burnableHeader.maxy = 0;
		return;
	}

	comWorld.burnableHeader.minx = diskHeader->minx;
	comWorld.burnableHeader.maxx = diskHeader->maxx;
	comWorld.burnableHeader.miny = diskHeader->miny;
	comWorld.burnableHeader.maxy = diskHeader->maxy;

	const DiskBurnableCell *in = (const DiskBurnableCell *)Com_GetBspLump( LUMP_BURNABLECELLS, sizeof( DiskBurnableCell ), &count );
	comWorld.numBurnableCells = count;
	comWorld.burnableCells = (ComBurnableCell *)Hunk_AllocInternal( sizeof( ComBurnableCell ) * count );

	const DiskBurnableBlock *blocks = (const DiskBurnableBlock *)Com_GetBspLump( LUMP_BURNABLECELLDATA, sizeof( DiskBurnableBlock ), &blockCount );
	for ( unsigned int n = 0; n < count; ++n, ++in )
	{
		ComBurnableCell *out = &comWorld.burnableCells[n];
		out->x = in->x;
		out->y = in->y;
		const DiskBurnableBlock *block = &blocks[in->dataIndex];
		int dataBytes = sizeof( DiskBurnableBlock );
		out->data = (unsigned char *)Hunk_AllocInternal( dataBytes );
		for ( int x = 0; x < 32; ++x )
			Com_PackBurnableSample( &block->data[x], &out->data[x] );
	}

	qsort( comWorld.burnableCells, comWorld.numBurnableCells, sizeof( ComBurnableCell ), Com_BurnableCellSort );
}

static void Com_LoadPrimaryLights_Version14( void )
{
	comWorld.primaryLightCount = 2;
	comWorld.primaryLights = (ComPrimaryLight *)Hunk_AllocInternal( sizeof( ComPrimaryLight ) * 2 );
	comWorld.primaryLights[1].type = GFX_LIGHT_TYPE_DIR;
}

/*
=============
Com_LoadPrimaryLights_Version16
=============
*/
static void Com_LoadPrimaryLights_Version16( void )
{
	unsigned int primaryLightCount;
	const DiskPrimaryLight_Version16 *diskLights = (const DiskPrimaryLight_Version16 *)Com_GetBspLump( LUMP_PRIMARY_LIGHTS, sizeof( DiskPrimaryLight_Version16 ), &primaryLightCount );
	if ( primaryLightCount <= 1 )
		Com_Error( ERR_DROP, "no primary lights in bsp\n" );

	comWorld.primaryLightCount = primaryLightCount;
	comWorld.primaryLights = (ComPrimaryLight *)Hunk_AllocInternal( sizeof( ComPrimaryLight ) * primaryLightCount );
	ComPrimaryLight *out = comWorld.primaryLights;
	const DiskPrimaryLight_Version16 *in = diskLights;
	for ( unsigned int i = 0; i < primaryLightCount; ++i, ++in, ++out )
	{
		out->type = in->type;
		out->canUseShadowMap = 0;
		out->primaryLightIndex = 1000;
		out->exponent = truncate_cast< unsigned char >( in->exponent );
		out->unused = 0;
		Vec3Copy( in->color, out->color );
		Vec3Copy( in->dir, out->dir );
		Vec3Copy( in->origin, out->origin );
		out->radius = in->radius;
		out->cosHalfFovOuter = in->cosHalfFovOuter;
		out->cosHalfFovInner = in->cosHalfFovInner;
		out->cosHalfFovExpanded = out->cosHalfFovOuter;
		out->rotationLimit = 1.0f;
		out->translationLimit = 0.0f;
		if ( in->type != GFX_LIGHT_TYPE_NONE && in->type != GFX_LIGHT_TYPE_DIR )
			out->defName = Com_GetLightDefName( in->defName, comWorld.primaryLights, i );
		else
			out->defName = NULL;
	}
}

static void Com_LoadPrimaryLights( void )
{
	unsigned int version = comBspGlob.header->version;
	if ( version <= BSP_VERSION_LEGACY_LIGHTS_V14 )
	{
		Com_LoadPrimaryLights_Version14();
		return;
	}
	if ( version <= BSP_VERSION_LEGACY_LIGHTS_V16 )
	{
		Com_LoadPrimaryLights_Version16();
		return;
	}

	unsigned int primaryLightCount;
	const DiskPrimaryLight *diskLights = (const DiskPrimaryLight *)Com_GetBspLump( LUMP_PRIMARY_LIGHTS, sizeof( DiskPrimaryLight ), &primaryLightCount );
	if ( primaryLightCount <= 1 )
		Com_Error( ERR_DROP, "no primary lights in bsp\n" );

	comWorld.primaryLightCount = primaryLightCount;
	comWorld.primaryLights = (ComPrimaryLight *)Hunk_AllocInternal( sizeof( ComPrimaryLight ) * primaryLightCount );
	ComPrimaryLight *out = comWorld.primaryLights;
	const DiskPrimaryLight *in = diskLights;
	for ( unsigned int i = 0; i < primaryLightCount; ++i, ++in, ++out )
	{
		out->type = in->type;
		out->canUseShadowMap = in->canUseShadowMap;
		out->primaryLightIndex = in->cullDist;
		out->exponent = truncate_cast< unsigned char >( in->exponent );
		out->unused = (unsigned char)in->priority;
		Vec3Copy( in->color, out->color );
		Vec3Copy( in->dir, out->dir );
		Vec3Copy( in->origin, out->origin );
		out->radius = in->radius;
		out->cosHalfFovOuter = in->cosHalfFovOuter;
		out->cosHalfFovInner = in->cosHalfFovInner;
		out->rotationLimit = in->rotationLimit;
		out->translationLimit = in->translationLimit;
		if ( in->type != GFX_LIGHT_TYPE_NONE && in->type != GFX_LIGHT_TYPE_DIR )
		{
			out->defName = Com_GetLightDefName( in->defName, comWorld.primaryLights, i );
			if ( out->cosHalfFovInner <= out->cosHalfFovOuter )
				out->cosHalfFovInner = out->cosHalfFovOuter * 0.75f + 0.25f;
			if ( out->rotationLimit == 1.0f )
				out->cosHalfFovExpanded = out->cosHalfFovOuter;
			else if ( out->rotationLimit <= -out->cosHalfFovOuter )
				out->cosHalfFovExpanded = -1.0f;
			else
				out->cosHalfFovExpanded = CosOfSumOfArcCos( out->cosHalfFovOuter, out->rotationLimit );
		}
		else
		{
			out->defName = NULL;
			out->cosHalfFovExpanded = in->cosHalfFovOuter;
		}
	}
}

void Com_LoadWorld_LoadObj( const char *name )
{
	Com_LoadPrimaryLights();
	Com_LoadWaterData();
	Com_LoadBurnableData();
	unsigned int len = strlen( name ) + 1;
	char *copy = (char *)Hunk_AllocAlignInternal( len, 1 );
	memcpy( copy, name, len );
	comWorld.name = copy;
	comWorld.isInUse = 1;
}
