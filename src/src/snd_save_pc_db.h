/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef SND_SAVE_PC_DB_H
#define SND_SAVE_PC_DB_H
int *varsnd_alias_type_t;
int *streamsnd_alias_type_t;
int *outsnd_alias_type_t;
int *varsnd_category_t;
int *streamsnd_category_t;
int *outsnd_category_t;
SndCurveType *varsnd_limit_type_t;
SndCurveType *streamsnd_limit_type_t;
SndCurveType *outsnd_limit_type_t;
SndPanType *varsnd_randomize_type_t;
SndPanType *streamsnd_randomize_type_t;
SndPanType *outsnd_randomize_type_t;
SndCurveData *varsnd_curve_t;
SndCurveData *streamsnd_curve_t;
SndCurveData *outsnd_curve_t;
SndGlobalIntTable *varsnd_bus_info_t;
SndGlobalIntTable *streamsnd_bus_info_t;
SndGlobalIntTable *outsnd_bus_info_t;
SndGlobalFloatTable *varsnd_reverb_patch_t;
SndGlobalFloatTable *streamsnd_reverb_patch_t;
SndGlobalFloatTable *outsnd_reverb_patch_t;
SndGlobalChannelMap *varsnd_speaker_map;
SndGlobalChannelMap *streamsnd_speaker_map;
SndGlobalChannelMap *outsnd_speaker_map;
SndGlobalSpeakerMap *varsnd_speaker_map_set;
SndGlobalSpeakerMap *streamsnd_speaker_map_set;
SndGlobalSpeakerMap *outsnd_speaker_map_set;
SndGlobalPan *varsnd_master_effect_t;
SndGlobalPan *streamsnd_master_effect_t;
SndGlobalPan *outsnd_master_effect_t;
SndDriverGlobals *varSndDriverGlobals;
SndDriverGlobals *streamSndDriverGlobals;
SndDriverGlobals *outSndDriverGlobals;
SndDriverGlobals * *varSndDriverGlobalsPtr;
SndDriverGlobals * *streamSndDriverGlobalsPtr;
SndDriverGlobals * *outSndDriverGlobalsPtr;
PackIndexHeader *varPackIndexHeader;
PackIndexHeader *streamPackIndexHeader;
PackIndexHeader *outPackIndexHeader;
PackIndexEntry *varPackIndexEntry;
PackIndexEntry *streamPackIndexEntry;
PackIndexEntry *outPackIndexEntry;
PackIndex *varPackIndex;
PackIndex *streamPackIndex;
PackIndex *outPackIndex;
PackIndex * *varPackIndexPtr;
PackIndex * *streamPackIndexPtr;
PackIndex * *outPackIndexPtr;

static int *AllocSave_snd_category_t();
static void Save_snd_category_t( bool atStreamStart );
static SndCurveType *AllocSave_snd_limit_type_t();
static void Save_snd_limit_type_t( bool atStreamStart );
static void Mark_snd_limit_type_t( bool atStreamStart );
static void Mark_snd_limit_type_tArray( bool atStreamStart, int count );
static SndPanType *AllocSave_snd_randomize_type_t();
static void Save_snd_randomize_type_t( bool atStreamStart );
static void Mark_snd_randomize_type_t( bool atStreamStart );
static void Mark_snd_randomize_type_tArray( bool atStreamStart, int count );
static SndCurveData *AllocSave_snd_curve_t();
static SndGlobalIntTable *AllocSave_snd_bus_info_t();
static SndGlobalFloatTable *AllocSave_snd_reverb_patch_t();
static SndGlobalChannelMap *AllocSave_snd_speaker_map();
static SndGlobalSpeakerMap *AllocSave_snd_speaker_map_set();
static void Save_snd_speaker_map_set( bool atStreamStart );
static SndGlobalPan *AllocSave_snd_master_effect_t();
static SndDriverGlobals *AllocSave_SndDriverGlobals();
static void Mark_SndDriverGlobals( bool atStreamStart );
static SndDriverGlobals * *AllocSave_SndDriverGlobalsPtr();
static PackIndexHeader *AllocSave_PackIndexHeader();
static PackIndexEntry *AllocSave_PackIndexEntry();
static void Mark_PackIndexEntryArray( bool atStreamStart, int count );
static PackIndex *AllocSave_PackIndex();
static PackIndex * *AllocSave_PackIndexPtr();

static void Save_snd_limit_type_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_limit_type_t, sizeof( SndCurveType ), (void **)&outsnd_limit_type_t );
	Save_snd_limit_type_tEndian( varsnd_limit_type_t, outsnd_limit_type_t );
}

void Save_snd_limit_type_tArray( bool atStreamStart, int count )
{
	SndCurveType *var;
	SndCurveType *stream;
	SndCurveType *out;
	int i;

	Save_Stream( atStreamStart, varsnd_limit_type_t, count * sizeof( SndCurveType ), (void **)&outsnd_limit_type_t );
	var = varsnd_limit_type_t;
	stream = streamsnd_limit_type_t;
	out = outsnd_limit_type_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_limit_type_t = var;
		streamsnd_limit_type_t = stream;
		outsnd_limit_type_t = out;
		Save_snd_limit_type_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_snd_randomize_type_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_randomize_type_t, sizeof( SndPanType ), (void **)&outsnd_randomize_type_t );
	Save_snd_randomize_type_tEndian( varsnd_randomize_type_t, outsnd_randomize_type_t );
}

void Save_snd_randomize_type_tArray( bool atStreamStart, int count )
{
	SndPanType *var;
	SndPanType *stream;
	SndPanType *out;
	int i;

	Save_Stream( atStreamStart, varsnd_randomize_type_t, count * sizeof( SndPanType ), (void **)&outsnd_randomize_type_t );
	var = varsnd_randomize_type_t;
	stream = streamsnd_randomize_type_t;
	out = outsnd_randomize_type_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_randomize_type_t = var;
		streamsnd_randomize_type_t = stream;
		outsnd_randomize_type_t = out;
		Save_snd_randomize_type_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Mark_SndDriverGlobals( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varSndDriverGlobals, sizeof( SndDriverGlobals ) );
	varXString = &varSndDriverGlobals->name;
	Mark_XString( false );
}

void Save_snd_curve_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_curve_t, sizeof( SndCurveData ), (void **)&outsnd_curve_t );
	varint = &varsnd_curve_t->knotCount;
	streamint = &streamsnd_curve_t->knotCount;
	outint = &outsnd_curve_t->knotCount;
	Save_int( false );
	varvec2_t = varsnd_curve_t->knots;
	streamvec2_t = streamsnd_curve_t->knots;
	outvec2_t = outsnd_curve_t->knots;
	Save_vec2_tArray( false, 8 );
}

void Save_snd_curve_tArray( bool atStreamStart, int count )
{
	SndCurveData *var;
	SndCurveData *stream;
	SndCurveData *out;
	int i;

	Save_Stream( atStreamStart, varsnd_curve_t, count * sizeof( SndCurveData ), (void **)&outsnd_curve_t );
	var = varsnd_curve_t;
	stream = streamsnd_curve_t;
	out = outsnd_curve_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_curve_t = var;
		streamsnd_curve_t = stream;
		outsnd_curve_t = out;
		Save_snd_curve_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_snd_category_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_category_t, sizeof( int ), (void **)&outsnd_category_t );
	Save_snd_category_tEndian( varsnd_category_t, outsnd_category_t );
}

void Save_snd_bus_info_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_bus_info_t, sizeof( SndGlobalIntTable ), (void **)&outsnd_bus_info_t );
	varfloat = &varsnd_bus_info_t->primaryValue;
	streamfloat = &streamsnd_bus_info_t->primaryValue;
	outfloat = &outsnd_bus_info_t->primaryValue;
	Save_float( false );
	varint = &varsnd_bus_info_t->values[0];
	streamint = &streamsnd_bus_info_t->values[0];
	outint = &outsnd_bus_info_t->values[0];
	Save_int( false );
	varint = &varsnd_bus_info_t->values[1];
	streamint = &streamsnd_bus_info_t->values[1];
	outint = &outsnd_bus_info_t->values[1];
	Save_int( false );
	varint = &varsnd_bus_info_t->values[2];
	streamint = &streamsnd_bus_info_t->values[2];
	outint = &outsnd_bus_info_t->values[2];
	Save_int( false );
	varint = &varsnd_bus_info_t->values[3];
	streamint = &streamsnd_bus_info_t->values[3];
	outint = &outsnd_bus_info_t->values[3];
	Save_int( false );
	varint = &varsnd_bus_info_t->values[4];
	streamint = &streamsnd_bus_info_t->values[4];
	outint = &outsnd_bus_info_t->values[4];
	Save_int( false );
	varsnd_category_t = &varsnd_bus_info_t->values[5];
	streamsnd_category_t = &streamsnd_bus_info_t->values[5];
	outsnd_category_t = &outsnd_bus_info_t->values[5];
	Save_snd_category_t( false );
	varsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &varsnd_bus_info_t->values[6] );
	streamsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &streamsnd_bus_info_t->values[6] );
	outsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &outsnd_bus_info_t->values[6] );
	Save_snd_limit_type_t( false );
}

void Save_snd_bus_info_tArray( bool atStreamStart, int count )
{
	SndGlobalIntTable *var;
	SndGlobalIntTable *stream;
	SndGlobalIntTable *out;
	int i;

	Save_Stream( atStreamStart, varsnd_bus_info_t, count * sizeof( SndGlobalIntTable ), (void **)&outsnd_bus_info_t );
	var = varsnd_bus_info_t;
	stream = streamsnd_bus_info_t;
	out = outsnd_bus_info_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_bus_info_t = var;
		streamsnd_bus_info_t = stream;
		outsnd_bus_info_t = out;
		Save_snd_bus_info_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_snd_reverb_patch_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_reverb_patch_t, sizeof( SndGlobalFloatTable ), (void **)&outsnd_reverb_patch_t );
	varfloat = &varsnd_reverb_patch_t->values[0];
	streamfloat = &streamsnd_reverb_patch_t->values[0];
	outfloat = &outsnd_reverb_patch_t->values[0];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[1];
	streamfloat = &streamsnd_reverb_patch_t->values[1];
	outfloat = &outsnd_reverb_patch_t->values[1];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[2];
	streamfloat = &streamsnd_reverb_patch_t->values[2];
	outfloat = &outsnd_reverb_patch_t->values[2];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[3];
	streamfloat = &streamsnd_reverb_patch_t->values[3];
	outfloat = &outsnd_reverb_patch_t->values[3];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[4];
	streamfloat = &streamsnd_reverb_patch_t->values[4];
	outfloat = &outsnd_reverb_patch_t->values[4];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[5];
	streamfloat = &streamsnd_reverb_patch_t->values[5];
	outfloat = &outsnd_reverb_patch_t->values[5];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[6];
	streamfloat = &streamsnd_reverb_patch_t->values[6];
	outfloat = &outsnd_reverb_patch_t->values[6];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[7];
	streamfloat = &streamsnd_reverb_patch_t->values[7];
	outfloat = &outsnd_reverb_patch_t->values[7];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[8];
	streamfloat = &streamsnd_reverb_patch_t->values[8];
	outfloat = &outsnd_reverb_patch_t->values[8];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[9];
	streamfloat = &streamsnd_reverb_patch_t->values[9];
	outfloat = &outsnd_reverb_patch_t->values[9];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[10];
	streamfloat = &streamsnd_reverb_patch_t->values[10];
	outfloat = &outsnd_reverb_patch_t->values[10];
	Save_float( false );
	varfloat = &varsnd_reverb_patch_t->values[11];
	streamfloat = &streamsnd_reverb_patch_t->values[11];
	outfloat = &outsnd_reverb_patch_t->values[11];
	Save_float( false );
}

void Save_snd_reverb_patch_tArray( bool atStreamStart, int count )
{
	SndGlobalFloatTable *var;
	SndGlobalFloatTable *stream;
	SndGlobalFloatTable *out;
	int i;

	Save_Stream( atStreamStart, varsnd_reverb_patch_t, count * sizeof( SndGlobalFloatTable ), (void **)&outsnd_reverb_patch_t );
	var = varsnd_reverb_patch_t;
	stream = streamsnd_reverb_patch_t;
	out = outsnd_reverb_patch_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_reverb_patch_t = var;
		streamsnd_reverb_patch_t = stream;
		outsnd_reverb_patch_t = out;
		Save_snd_reverb_patch_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_snd_speaker_map( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_speaker_map, sizeof( SndGlobalChannelMap ), (void **)&outsnd_speaker_map );
	varint = &varsnd_speaker_map->inputChannelCount;
	streamint = &streamsnd_speaker_map->inputChannelCount;
	outint = &outsnd_speaker_map->inputChannelCount;
	Save_int( false );
	varint = &varsnd_speaker_map->outputChannelCount;
	streamint = &streamsnd_speaker_map->outputChannelCount;
	outint = &outsnd_speaker_map->outputChannelCount;
	Save_int( false );
	varfloat = varsnd_speaker_map->matrix;
	streamfloat = streamsnd_speaker_map->matrix;
	outfloat = outsnd_speaker_map->matrix;
	Save_floatArray( false, 16 );
}

void Save_snd_speaker_mapArray( bool atStreamStart, int count )
{
	SndGlobalChannelMap *var;
	SndGlobalChannelMap *stream;
	SndGlobalChannelMap *out;
	int i;

	Save_Stream( atStreamStart, varsnd_speaker_map, count * sizeof( SndGlobalChannelMap ), (void **)&outsnd_speaker_map );
	var = varsnd_speaker_map;
	stream = streamsnd_speaker_map;
	out = outsnd_speaker_map;
	for ( i = 0; i < count; ++i )
	{
		varsnd_speaker_map = var;
		streamsnd_speaker_map = stream;
		outsnd_speaker_map = out;
		Save_snd_speaker_map( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_snd_speaker_map_set( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_speaker_map_set, sizeof( SndGlobalSpeakerMap ), (void **)&outsnd_speaker_map_set );
	varsnd_speaker_map = varsnd_speaker_map_set->channelMaps[0];
	streamsnd_speaker_map = streamsnd_speaker_map_set->channelMaps[0];
	outsnd_speaker_map = outsnd_speaker_map_set->channelMaps[0];
	Save_snd_speaker_mapArray( false, 4 );
}

void Save_snd_speaker_map_setArray( bool atStreamStart, int count )
{
	SndGlobalSpeakerMap *var;
	SndGlobalSpeakerMap *stream;
	SndGlobalSpeakerMap *out;
	int i;

	Save_Stream( atStreamStart, varsnd_speaker_map_set, count * sizeof( SndGlobalSpeakerMap ), (void **)&outsnd_speaker_map_set );
	var = varsnd_speaker_map_set;
	stream = streamsnd_speaker_map_set;
	out = outsnd_speaker_map_set;
	for ( i = 0; i < count; ++i )
	{
		varsnd_speaker_map_set = var;
		streamsnd_speaker_map_set = stream;
		outsnd_speaker_map_set = out;
		Save_snd_speaker_map_set( false );
		++var;
		++stream;
		++out;
	}
}

void Save_snd_master_effect_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_master_effect_t, sizeof( SndGlobalPan ), (void **)&outsnd_master_effect_t );
	varfloat = &varsnd_master_effect_t->levels[0];
	streamfloat = &streamsnd_master_effect_t->levels[0];
	outfloat = &outsnd_master_effect_t->levels[0];
	Save_float( false );
	varfloat = &varsnd_master_effect_t->levels[1];
	streamfloat = &streamsnd_master_effect_t->levels[1];
	outfloat = &outsnd_master_effect_t->levels[1];
	Save_float( false );
	varfloat = &varsnd_master_effect_t->levels[2];
	streamfloat = &streamsnd_master_effect_t->levels[2];
	outfloat = &outsnd_master_effect_t->levels[2];
	Save_float( false );
	varfloat = &varsnd_master_effect_t->levels[3];
	streamfloat = &streamsnd_master_effect_t->levels[3];
	outfloat = &outsnd_master_effect_t->levels[3];
	Save_float( false );
	varfloat = &varsnd_master_effect_t->levels[4];
	streamfloat = &streamsnd_master_effect_t->levels[4];
	outfloat = &outsnd_master_effect_t->levels[4];
	Save_float( false );
	varfloat = &varsnd_master_effect_t->levels[5];
	streamfloat = &streamsnd_master_effect_t->levels[5];
	outfloat = &outsnd_master_effect_t->levels[5];
	Save_float( false );
}

void Save_snd_master_effect_tArray( bool atStreamStart, int count )
{
	SndGlobalPan *var;
	SndGlobalPan *stream;
	SndGlobalPan *out;
	int i;

	Save_Stream( atStreamStart, varsnd_master_effect_t, count * sizeof( SndGlobalPan ), (void **)&outsnd_master_effect_t );
	var = varsnd_master_effect_t;
	stream = streamsnd_master_effect_t;
	out = outsnd_master_effect_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_master_effect_t = var;
		streamsnd_master_effect_t = stream;
		outsnd_master_effect_t = out;
		Save_snd_master_effect_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_SndDriverGlobals( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_SNDDRIVER_GLOBALS, varSndDriverGlobals );
	Save_Stream( atStreamStart, varSndDriverGlobals, sizeof( SndDriverGlobals ), (void **)&outSndDriverGlobals );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varSndDriverGlobals->name;
	streamXString = &streamSndDriverGlobals->name;
	outXString = &outSndDriverGlobals->name;
	Save_XString( false );
	varsnd_reverb_patch_t = varSndDriverGlobals->volumes;
	streamsnd_reverb_patch_t = streamSndDriverGlobals->volumes;
	outsnd_reverb_patch_t = outSndDriverGlobals->volumes;
	Save_snd_reverb_patch_tArray( false, 64 );
	varsnd_bus_info_t = varSndDriverGlobals->groups;
	streamsnd_bus_info_t = streamSndDriverGlobals->groups;
	outsnd_bus_info_t = outSndDriverGlobals->groups;
	Save_snd_bus_info_tArray( false, 64 );
	varsnd_curve_t = varSndDriverGlobals->curves;
	streamsnd_curve_t = streamSndDriverGlobals->curves;
	outsnd_curve_t = outSndDriverGlobals->curves;
	Save_snd_curve_tArray( false, 32 );
	varsnd_speaker_map_set = varSndDriverGlobals->speakerMaps;
	streamsnd_speaker_map_set = streamSndDriverGlobals->speakerMaps;
	outsnd_speaker_map_set = outSndDriverGlobals->speakerMaps;
	Save_snd_speaker_map_setArray( false, 32 );
	varsnd_master_effect_t = varSndDriverGlobals->pans;
	streamsnd_master_effect_t = streamSndDriverGlobals->pans;
	outsnd_master_effect_t = outSndDriverGlobals->pans;
	Save_snd_master_effect_tArray( false, 16 );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static SndDriverGlobals *AllocSave_SndDriverGlobals()
{
	return reinterpret_cast< SndDriverGlobals * >( DB_AllocStreamPos( 3 ) );
}

void Save_SndDriverGlobalsPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varSndDriverGlobalsPtr, sizeof( SndDriverGlobals * ), (void **)&outSndDriverGlobalsPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varSndDriverGlobalsPtr )
	{
		*outSndDriverGlobalsPtr = reinterpret_cast< SndDriverGlobals * >( DB_FindStreamData( *varSndDriverGlobalsPtr ) );
		assert( *outSndDriverGlobalsPtr != reinterpret_cast< SndDriverGlobals * >( 0xFFFFFFFF ) );
		if ( !*outSndDriverGlobalsPtr )
		{
			*outSndDriverGlobalsPtr = AllocSave_SndDriverGlobals();
			varSndDriverGlobals = *varSndDriverGlobalsPtr;
			streamSndDriverGlobals = *outSndDriverGlobalsPtr;
			DB_AddStreamData( *varSndDriverGlobalsPtr, DB_ConvertPointerToAlias( streamSndDriverGlobalsPtr, reinterpret_cast< unsigned int * >( outSndDriverGlobalsPtr ) ) );
			Save_SndDriverGlobals( true );
		}
	}
	DB_PopStreamPos();
}

void Save_PackIndexHeader( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPackIndexHeader, sizeof( PackIndexHeader ), (void **)&outPackIndexHeader );
	varuint = &varPackIndexHeader->magic;
	streamuint = &streamPackIndexHeader->magic;
	outuint = &outPackIndexHeader->magic;
	Save_uint( false );
	varuint = &varPackIndexHeader->version;
	streamuint = &streamPackIndexHeader->version;
	outuint = &outPackIndexHeader->version;
	Save_uint( false );
	varuint = &varPackIndexHeader->count;
	streamuint = &streamPackIndexHeader->count;
	outuint = &outPackIndexHeader->count;
	Save_uint( false );
	varuint = &varPackIndexHeader->totalSize;
	streamuint = &streamPackIndexHeader->totalSize;
	outuint = &outPackIndexHeader->totalSize;
	Save_uint( false );
	varuint = &varPackIndexHeader->flags;
	streamuint = &streamPackIndexHeader->flags;
	outuint = &outPackIndexHeader->flags;
	Save_uint( false );
}

void Save_PackIndexEntry( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPackIndexEntry, sizeof( PackIndexEntry ), (void **)&outPackIndexEntry );
	varuint = &varPackIndexEntry->hash;
	streamuint = &streamPackIndexEntry->hash;
	outuint = &outPackIndexEntry->hash;
	Save_uint( false );
	varuint = &varPackIndexEntry->offset;
	streamuint = &streamPackIndexEntry->offset;
	outuint = &outPackIndexEntry->offset;
	Save_uint( false );
	varuint = &varPackIndexEntry->size;
	streamuint = &streamPackIndexEntry->size;
	outuint = &outPackIndexEntry->size;
	Save_uint( false );
}

void Save_PackIndexEntryArray( bool atStreamStart, int count )
{
	PackIndexEntry *var;
	PackIndexEntry *stream;
	PackIndexEntry *out;
	int i;

	Save_Stream( atStreamStart, varPackIndexEntry, count * sizeof( PackIndexEntry ), (void **)&outPackIndexEntry );
	var = varPackIndexEntry;
	stream = streamPackIndexEntry;
	out = outPackIndexEntry;
	for ( i = 0; i < count; ++i )
	{
		varPackIndexEntry = var;
		streamPackIndexEntry = stream;
		outPackIndexEntry = out;
		Save_PackIndexEntry( false );
		++var;
		++stream;
		++out;
	}
}

static PackIndexEntry *AllocSave_PackIndexEntry()
{
	return reinterpret_cast< PackIndexEntry * >( DB_AllocStreamPos( 3 ) );
}

void Save_PackIndex( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_PACK_INDEX, varPackIndex );
	Save_Stream( atStreamStart, varPackIndex, sizeof( PackIndex ), (void **)&outPackIndex );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varPackIndex->name;
	streamXString = &streamPackIndex->name;
	outXString = &outPackIndex->name;
	Save_XString( false );
	varPackIndexHeader = &varPackIndex->header;
	streamPackIndexHeader = &streamPackIndex->header;
	outPackIndexHeader = &outPackIndex->header;
	Save_PackIndexHeader( false );
	if ( varPackIndex->entries )
	{
		assert( !DB_FindStreamData( varPackIndex->entries ) );
		outPackIndex->entries = AllocSave_PackIndexEntry();
		varPackIndexEntry = varPackIndex->entries;
		streamPackIndexEntry = outPackIndex->entries;
		DB_AddStreamPointer( varPackIndex->entries, outPackIndex->entries );
		outPackIndex->entries = reinterpret_cast< PackIndexEntry * >( 0xFFFFFFFF );
		Save_PackIndexEntryArray( true, varPackIndex->header.count );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static PackIndex *AllocSave_PackIndex()
{
	return reinterpret_cast< PackIndex * >( DB_AllocStreamPos( 3 ) );
}

void Save_PackIndexPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPackIndexPtr, sizeof( PackIndex * ), (void **)&outPackIndexPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varPackIndexPtr )
	{
		*outPackIndexPtr = reinterpret_cast< PackIndex * >( DB_FindStreamData( *varPackIndexPtr ) );
		assert( *outPackIndexPtr != reinterpret_cast< PackIndex * >( 0xFFFFFFFF ) );
		if ( !*outPackIndexPtr )
		{
			*outPackIndexPtr = AllocSave_PackIndex();
			varPackIndex = *varPackIndexPtr;
			streamPackIndex = *outPackIndexPtr;
			DB_AddStreamData( *varPackIndexPtr, DB_ConvertPointerToAlias( streamPackIndexPtr, reinterpret_cast< unsigned int * >( outPackIndexPtr ) ) );
			Save_PackIndex( true );
		}
	}
	DB_PopStreamPos();
}

void Mark_SndDriverGlobalsPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varSndDriverGlobalsPtr, sizeof( SndDriverGlobals * ) );
	if ( *varSndDriverGlobalsPtr )
	{
		if ( !DB_FindStreamData( *varSndDriverGlobalsPtr ) )
		{
			varSndDriverGlobals = *varSndDriverGlobalsPtr;
			DB_AddStreamData( *varSndDriverGlobalsPtr, 0xFFFFFFFF );
			Mark_SndDriverGlobals( true );
		}
	}
}

static void Mark_PackIndexEntryArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varPackIndexEntry, count * sizeof( PackIndexEntry ) );
}

void Mark_PackIndex( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPackIndex, sizeof( PackIndex ) );
	varXString = &varPackIndex->name;
	Mark_XString( false );
	if ( varPackIndex->entries )
	{
		varPackIndexEntry = varPackIndex->entries;
		DB_AddStreamData( varPackIndex->entries, 0xFFFFFFFF );
		Mark_PackIndexEntryArray( true, varPackIndex->header.count );
	}
}

void Mark_PackIndexPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPackIndexPtr, sizeof( PackIndex * ) );
	if ( *varPackIndexPtr )
	{
		if ( !DB_FindStreamData( *varPackIndexPtr ) )
		{
			varPackIndex = *varPackIndexPtr;
			DB_AddStreamData( *varPackIndexPtr, 0xFFFFFFFF );
			Mark_PackIndex( true );
		}
	}
}

static int *AllocSave_snd_category_t()
{
	return reinterpret_cast< int * >( DB_AllocStreamPos( 3 ) );
}

static SndCurveType *AllocSave_snd_limit_type_t()
{
	return reinterpret_cast< SndCurveType * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_snd_limit_type_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_limit_type_t, sizeof( SndCurveType ) );
}

static void Mark_snd_limit_type_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varsnd_limit_type_t, count * sizeof( SndCurveType ) );
}

static SndPanType *AllocSave_snd_randomize_type_t()
{
	return reinterpret_cast< SndPanType * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_snd_randomize_type_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_randomize_type_t, sizeof( SndPanType ) );
}

static void Mark_snd_randomize_type_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varsnd_randomize_type_t, count * sizeof( SndPanType ) );
}

static SndCurveData *AllocSave_snd_curve_t()
{
	return reinterpret_cast< SndCurveData * >( DB_AllocStreamPos( 3 ) );
}

static SndGlobalIntTable *AllocSave_snd_bus_info_t()
{
	return reinterpret_cast< SndGlobalIntTable * >( DB_AllocStreamPos( 3 ) );
}

static SndGlobalFloatTable *AllocSave_snd_reverb_patch_t()
{
	return reinterpret_cast< SndGlobalFloatTable * >( DB_AllocStreamPos( 3 ) );
}

static SndGlobalChannelMap *AllocSave_snd_speaker_map()
{
	return reinterpret_cast< SndGlobalChannelMap * >( DB_AllocStreamPos( 3 ) );
}

static SndGlobalSpeakerMap *AllocSave_snd_speaker_map_set()
{
	return reinterpret_cast< SndGlobalSpeakerMap * >( DB_AllocStreamPos( 3 ) );
}

static SndGlobalPan *AllocSave_snd_master_effect_t()
{
	return reinterpret_cast< SndGlobalPan * >( DB_AllocStreamPos( 3 ) );
}

static SndDriverGlobals * *AllocSave_SndDriverGlobalsPtr()
{
	return reinterpret_cast< SndDriverGlobals * * >( DB_AllocStreamPos( 3 ) );
}

static PackIndexHeader *AllocSave_PackIndexHeader()
{
	return reinterpret_cast< PackIndexHeader * >( DB_AllocStreamPos( 3 ) );
}

static PackIndex * *AllocSave_PackIndexPtr()
{
	return reinterpret_cast< PackIndex * * >( DB_AllocStreamPos( 3 ) );
}

#endif
