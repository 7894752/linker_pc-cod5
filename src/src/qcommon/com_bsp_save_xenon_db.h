/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef COM_BSP_SAVE_XENON_DB_H
#define COM_BSP_SAVE_XENON_DB_H
extern DynEntityClient *varDynEntityClient;
extern DynEntityClient *streamDynEntityClient;
extern DynEntityClient *outDynEntityClient;
extern DynEntityType *varDynEntityType;
extern DynEntityType *streamDynEntityType;
extern DynEntityType *outDynEntityType;
extern DynEntityDef *varDynEntityDef;
extern DynEntityDef *streamDynEntityDef;
extern DynEntityDef *outDynEntityDef;
ComPrimaryLight *varComPrimaryLight;
ComPrimaryLight *streamComPrimaryLight;
ComPrimaryLight *outComPrimaryLight;
ComWaterCell *varComWaterCell;
ComWaterCell *streamComWaterCell;
ComWaterCell *outComWaterCell;
byte *varComBurnableSample;
byte *streamComBurnableSample;
byte *outComBurnableSample;
ComBurnableCell *varComBurnableCell;
ComBurnableCell *streamComBurnableCell;
ComBurnableCell *outComBurnableCell;
ComWaterHeader *varComWaterHeader;
ComWaterHeader *streamComWaterHeader;
ComWaterHeader *outComWaterHeader;
ComBurnableHeader *varComBurnableHeader;
ComBurnableHeader *streamComBurnableHeader;
ComBurnableHeader *outComBurnableHeader;
ComWorld *varComWorld;
ComWorld *streamComWorld;
ComWorld *outComWorld;
ComWorld * *varComWorldPtr;
ComWorld * *streamComWorldPtr;
ComWorld * *outComWorldPtr;

static ComPrimaryLight *AllocSave_ComPrimaryLight();
static void Mark_ComPrimaryLight( bool atStreamStart );
static ComWaterCell *AllocSave_ComWaterCell();
static void Save_ComWaterCell( bool atStreamStart );
static void Mark_ComWaterCellArray( bool atStreamStart, int count );
static byte *AllocSave_ComBurnableSample();
static void Save_ComBurnableSampleArray( bool atStreamStart, int count );
static void Mark_ComBurnableSampleArray( bool atStreamStart, int count );
static ComBurnableCell *AllocSave_ComBurnableCell();
static void Mark_ComBurnableCell( bool atStreamStart );
static ComWaterHeader *AllocSave_ComWaterHeader();
static ComBurnableHeader *AllocSave_ComBurnableHeader();
static ComWorld *AllocSave_ComWorld();
static ComWorld * *AllocSave_ComWorldPtr();

void Save_ComWorld( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_COMWORLD, varComWorld );
	Save_Stream( atStreamStart, varComWorld, sizeof( ComWorld ), (void **)&outComWorld );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varComWorld->name;
	streamXString = &streamComWorld->name;
	outXString = &outComWorld->name;
	Save_XString( false );
	varqboolean = &varComWorld->isInUse;
	streamqboolean = &streamComWorld->isInUse;
	outqboolean = &outComWorld->isInUse;
	Save_qboolean( false );
	varuint = &varComWorld->primaryLightCount;
	streamuint = &streamComWorld->primaryLightCount;
	outuint = &outComWorld->primaryLightCount;
	Save_uint( false );
	if ( varComWorld->primaryLights )
	{
		assert( !DB_FindStreamData( varComWorld->primaryLights ) );
		outComWorld->primaryLights = AllocSave_ComPrimaryLight();
		varComPrimaryLight = varComWorld->primaryLights;
		streamComPrimaryLight = outComWorld->primaryLights;
		DB_AddStreamPointer( varComWorld->primaryLights, outComWorld->primaryLights );
		outComWorld->primaryLights = reinterpret_cast< ComPrimaryLight * >( 0xFFFFFFFF );
		Save_ComPrimaryLightArray( true, varComWorld->primaryLightCount );
	}
	varComWaterHeader = &varComWorld->waterHeader;
	streamComWaterHeader = &streamComWorld->waterHeader;
	outComWaterHeader = &outComWorld->waterHeader;
	Save_ComWaterHeader( false );
	varuint = &varComWorld->numWaterCells;
	streamuint = &streamComWorld->numWaterCells;
	outuint = &outComWorld->numWaterCells;
	Save_uint( false );
	if ( varComWorld->waterCells )
	{
		assert( !DB_FindStreamData( varComWorld->waterCells ) );
		outComWorld->waterCells = AllocSave_ComWaterCell();
		varComWaterCell = varComWorld->waterCells;
		streamComWaterCell = outComWorld->waterCells;
		DB_AddStreamPointer( varComWorld->waterCells, outComWorld->waterCells );
		outComWorld->waterCells = reinterpret_cast< ComWaterCell * >( 0xFFFFFFFF );
		Save_ComWaterCellArray( true, varComWorld->numWaterCells );
	}
	varComBurnableHeader = &varComWorld->burnableHeader;
	streamComBurnableHeader = &streamComWorld->burnableHeader;
	outComBurnableHeader = &outComWorld->burnableHeader;
	Save_ComBurnableHeader( false );
	varuint = &varComWorld->numBurnableCells;
	streamuint = &streamComWorld->numBurnableCells;
	outuint = &outComWorld->numBurnableCells;
	Save_uint( false );
	if ( varComWorld->burnableCells )
	{
		assert( !DB_FindStreamData( varComWorld->burnableCells ) );
		outComWorld->burnableCells = AllocSave_ComBurnableCell();
		varComBurnableCell = varComWorld->burnableCells;
		streamComBurnableCell = outComWorld->burnableCells;
		DB_AddStreamPointer( varComWorld->burnableCells, outComWorld->burnableCells );
		outComWorld->burnableCells = reinterpret_cast< ComBurnableCell * >( 0xFFFFFFFF );
		Save_ComBurnableCellArray( true, varComWorld->numBurnableCells );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_ComWorldPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComWorldPtr, sizeof( ComWorld * ), (void **)&outComWorldPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varComWorldPtr )
	{
		*outComWorldPtr = reinterpret_cast< ComWorld * >( DB_FindStreamData( *varComWorldPtr ) );
		assert( *outComWorldPtr != reinterpret_cast< ComWorld * >( 0xFFFFFFFF ) );
		if ( !*outComWorldPtr )
		{
			*outComWorldPtr = AllocSave_ComWorld();
			varComWorld = *varComWorldPtr;
			streamComWorld = *outComWorldPtr;
			DB_AddStreamData( *varComWorldPtr, DB_ConvertPointerToAlias( streamComWorldPtr, reinterpret_cast< unsigned int * >( outComWorldPtr ) ) );
			Save_ComWorld( true );
		}
	}
	DB_PopStreamPos();
}

static void Save_ComWaterCell( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComWaterCell, sizeof( ComWaterCell ), (void **)&outComWaterCell );
	varint16_t = &varComWaterCell->waterheight;
	streamint16_t = &streamComWaterCell->waterheight;
	outint16_t = &outComWaterCell->waterheight;
	Save_int16_t( false );
}

static void Mark_ComPrimaryLight( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varComPrimaryLight, sizeof( ComPrimaryLight ) );
	varXString = &varComPrimaryLight->defName;
	Mark_XString( false );
}

void Save_ComPrimaryLight( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComPrimaryLight, sizeof( ComPrimaryLight ), (void **)&outComPrimaryLight );
	varint16_t = &varComPrimaryLight->primaryLightIndex;
	streamint16_t = &streamComPrimaryLight->primaryLightIndex;
	outint16_t = &outComPrimaryLight->primaryLightIndex;
	Save_int16_t( false );
	varvec3_t = &varComPrimaryLight->color;
	streamvec3_t = &streamComPrimaryLight->color;
	outvec3_t = &outComPrimaryLight->color;
	Save_vec3_t( false );
	varvec3_t = &varComPrimaryLight->dir;
	streamvec3_t = &streamComPrimaryLight->dir;
	outvec3_t = &outComPrimaryLight->dir;
	Save_vec3_t( false );
	varvec3_t = &varComPrimaryLight->origin;
	streamvec3_t = &streamComPrimaryLight->origin;
	outvec3_t = &outComPrimaryLight->origin;
	Save_vec3_t( false );
	varfloat = &varComPrimaryLight->radius;
	streamfloat = &streamComPrimaryLight->radius;
	outfloat = &outComPrimaryLight->radius;
	Save_float( false );
	varfloat = &varComPrimaryLight->cosHalfFovOuter;
	streamfloat = &streamComPrimaryLight->cosHalfFovOuter;
	outfloat = &outComPrimaryLight->cosHalfFovOuter;
	Save_float( false );
	varfloat = &varComPrimaryLight->cosHalfFovInner;
	streamfloat = &streamComPrimaryLight->cosHalfFovInner;
	outfloat = &outComPrimaryLight->cosHalfFovInner;
	Save_float( false );
	varfloat = &varComPrimaryLight->cosHalfFovExpanded;
	streamfloat = &streamComPrimaryLight->cosHalfFovExpanded;
	outfloat = &outComPrimaryLight->cosHalfFovExpanded;
	Save_float( false );
	varfloat = &varComPrimaryLight->rotationLimit;
	streamfloat = &streamComPrimaryLight->rotationLimit;
	outfloat = &outComPrimaryLight->rotationLimit;
	Save_float( false );
	varfloat = &varComPrimaryLight->translationLimit;
	streamfloat = &streamComPrimaryLight->translationLimit;
	outfloat = &outComPrimaryLight->translationLimit;
	Save_float( false );
	varXString = &varComPrimaryLight->defName;
	streamXString = &streamComPrimaryLight->defName;
	outXString = &outComPrimaryLight->defName;
	Save_XString( false );
}

void Save_ComPrimaryLightArray( bool atStreamStart, int count )
{
	ComPrimaryLight *var;
	ComPrimaryLight *stream;
	ComPrimaryLight *out;
	int i;

	Save_Stream( atStreamStart, varComPrimaryLight, count * sizeof( ComPrimaryLight ), (void **)&outComPrimaryLight );
	var = varComPrimaryLight;
	stream = streamComPrimaryLight;
	out = outComPrimaryLight;
	for ( i = 0; i < count; ++i )
	{
		varComPrimaryLight = var;
		streamComPrimaryLight = stream;
		outComPrimaryLight = out;
		Save_ComPrimaryLight( false );
		++var;
		++stream;
		++out;
	}
}

void Save_ComWaterCellArray( bool atStreamStart, int count )
{
	ComWaterCell *var;
	ComWaterCell *stream;
	ComWaterCell *out;
	int i;

	Save_Stream( atStreamStart, varComWaterCell, count * sizeof( ComWaterCell ), (void **)&outComWaterCell );
	var = varComWaterCell;
	stream = streamComWaterCell;
	out = outComWaterCell;
	for ( i = 0; i < count; ++i )
	{
		varComWaterCell = var;
		streamComWaterCell = stream;
		outComWaterCell = out;
		Save_ComWaterCell( false );
		++var;
		++stream;
		++out;
	}
}

static byte *AllocSave_ComBurnableSample()
{
	return reinterpret_cast< byte * >( DB_AllocStreamPos( 0 ) );
}

static void Save_ComBurnableSampleArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varComBurnableSample, count * sizeof( byte ), (void **)&outComBurnableSample );
}

void Save_ComBurnableCell( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComBurnableCell, sizeof( ComBurnableCell ), (void **)&outComBurnableCell );
	varint = &varComBurnableCell->x;
	streamint = &streamComBurnableCell->x;
	outint = &outComBurnableCell->x;
	Save_int( false );
	varint = &varComBurnableCell->y;
	streamint = &streamComBurnableCell->y;
	outint = &outComBurnableCell->y;
	Save_int( false );
	if ( varComBurnableCell->data )
	{
		assert( !DB_FindStreamData( varComBurnableCell->data ) );
		outComBurnableCell->data = AllocSave_ComBurnableSample();
		varComBurnableSample = varComBurnableCell->data;
		streamComBurnableSample = outComBurnableCell->data;
		DB_AddStreamPointer( varComBurnableCell->data, outComBurnableCell->data );
		outComBurnableCell->data = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_ComBurnableSampleArray( true, 32 );
	}
}

void Save_ComBurnableCellArray( bool atStreamStart, int count )
{
	ComBurnableCell *var;
	ComBurnableCell *stream;
	ComBurnableCell *out;
	int i;

	Save_Stream( atStreamStart, varComBurnableCell, count * sizeof( ComBurnableCell ), (void **)&outComBurnableCell );
	var = varComBurnableCell;
	stream = streamComBurnableCell;
	out = outComBurnableCell;
	for ( i = 0; i < count; ++i )
	{
		varComBurnableCell = var;
		streamComBurnableCell = stream;
		outComBurnableCell = out;
		Save_ComBurnableCell( false );
		++var;
		++stream;
		++out;
	}
}

void Save_ComWaterHeader( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComWaterHeader, sizeof( ComWaterHeader ), (void **)&outComWaterHeader );
	varint = &varComWaterHeader->minx;
	streamint = &streamComWaterHeader->minx;
	outint = &outComWaterHeader->minx;
	Save_int( false );
	varint = &varComWaterHeader->miny;
	streamint = &streamComWaterHeader->miny;
	outint = &outComWaterHeader->miny;
	Save_int( false );
	varint = &varComWaterHeader->maxx;
	streamint = &streamComWaterHeader->maxx;
	outint = &outComWaterHeader->maxx;
	Save_int( false );
	varint = &varComWaterHeader->maxy;
	streamint = &streamComWaterHeader->maxy;
	outint = &outComWaterHeader->maxy;
	Save_int( false );
}

void Save_ComBurnableHeader( bool atStreamStart )
{
	Save_Stream( atStreamStart, varComBurnableHeader, sizeof( ComBurnableHeader ), (void **)&outComBurnableHeader );
	varint = &varComBurnableHeader->minx;
	streamint = &streamComBurnableHeader->minx;
	outint = &outComBurnableHeader->minx;
	Save_int( false );
	varint = &varComBurnableHeader->miny;
	streamint = &streamComBurnableHeader->miny;
	outint = &outComBurnableHeader->miny;
	Save_int( false );
	varint = &varComBurnableHeader->maxx;
	streamint = &streamComBurnableHeader->maxx;
	outint = &outComBurnableHeader->maxx;
	Save_int( false );
	varint = &varComBurnableHeader->maxy;
	streamint = &streamComBurnableHeader->maxy;
	outint = &outComBurnableHeader->maxy;
	Save_int( false );
}

void Mark_ComPrimaryLightArray( bool atStreamStart, int count )
{
	ComPrimaryLight *var;
	int i;

	Mark_Stream( atStreamStart, varComPrimaryLight, count * sizeof( ComPrimaryLight ) );
	var = varComPrimaryLight;
	for ( i = 0; i < count; ++i )
	{
		varComPrimaryLight = var;
		Mark_ComPrimaryLight( false );
		++var;
	}
}

static void Mark_ComBurnableSampleArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varComBurnableSample, count * sizeof( byte ) );
}

static void Mark_ComBurnableCell( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varComBurnableCell, sizeof( ComBurnableCell ) );
	if ( varComBurnableCell->data )
	{
		varComBurnableSample = varComBurnableCell->data;
		DB_AddStreamData( varComBurnableCell->data, 0xFFFFFFFF );
		Mark_ComBurnableSampleArray( true, 32 );
	}
}

void Mark_ComBurnableCellArray( bool atStreamStart, int count )
{
	ComBurnableCell *var;
	int i;

	Mark_Stream( atStreamStart, varComBurnableCell, count * sizeof( ComBurnableCell ) );
	var = varComBurnableCell;
	for ( i = 0; i < count; ++i )
	{
		varComBurnableCell = var;
		Mark_ComBurnableCell( false );
		++var;
	}
}

static void Mark_ComWaterCellArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varComWaterCell, count * sizeof( ComWaterCell ) );
}

void Mark_ComWorld( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varComWorld, sizeof( ComWorld ) );
	varXString = &varComWorld->name;
	Mark_XString( false );
	if ( varComWorld->primaryLights )
	{
		varComPrimaryLight = varComWorld->primaryLights;
		DB_AddStreamData( varComWorld->primaryLights, 0xFFFFFFFF );
		Mark_ComPrimaryLightArray( true, varComWorld->primaryLightCount );
	}
	if ( varComWorld->waterCells )
	{
		varComWaterCell = varComWorld->waterCells;
		DB_AddStreamData( varComWorld->waterCells, 0xFFFFFFFF );
		Mark_ComWaterCellArray( true, varComWorld->numWaterCells );
	}
	if ( varComWorld->burnableCells )
	{
		varComBurnableCell = varComWorld->burnableCells;
		DB_AddStreamData( varComWorld->burnableCells, 0xFFFFFFFF );
		Mark_ComBurnableCellArray( true, varComWorld->numBurnableCells );
	}
}

void Mark_ComWorldPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varComWorldPtr, sizeof( ComWorld * ) );
	if ( *varComWorldPtr )
	{
		if ( !DB_FindStreamData( *varComWorldPtr ) )
		{
			varComWorld = *varComWorldPtr;
			DB_AddStreamData( *varComWorldPtr, 0xFFFFFFFF );
			Mark_ComWorld( true );
		}
	}
}

static ComPrimaryLight *AllocSave_ComPrimaryLight()
{
	return reinterpret_cast< ComPrimaryLight * >( DB_AllocStreamPos( 3 ) );
}

static ComWaterCell *AllocSave_ComWaterCell()
{
	return reinterpret_cast< ComWaterCell * >( DB_AllocStreamPos( 3 ) );
}

static ComBurnableCell *AllocSave_ComBurnableCell()
{
	return reinterpret_cast< ComBurnableCell * >( DB_AllocStreamPos( 3 ) );
}

static ComWaterHeader *AllocSave_ComWaterHeader()
{
	return reinterpret_cast< ComWaterHeader * >( DB_AllocStreamPos( 3 ) );
}

static ComBurnableHeader *AllocSave_ComBurnableHeader()
{
	return reinterpret_cast< ComBurnableHeader * >( DB_AllocStreamPos( 3 ) );
}

static ComWorld *AllocSave_ComWorld()
{
	return reinterpret_cast< ComWorld * >( DB_AllocStreamPos( 3 ) );
}

static ComWorld * *AllocSave_ComWorldPtr()
{
	return reinterpret_cast< ComWorld * * >( DB_AllocStreamPos( 3 ) );
}

#endif
