/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef COM_SNDALIAS_SAVE_PC_DB_H
#define COM_SNDALIAS_SAVE_PC_DB_H
byte *varchar_align_2048;
byte *streamchar_align_2048;
byte *outchar_align_2048;
StreamFileName *varStreamFileName;
StreamFileName *streamStreamFileName;
StreamFileName *outStreamFileName;
LoadedSound *varLoadedSound;
LoadedSound *streamLoadedSound;
LoadedSound *outLoadedSound;
LoadedSound * *varLoadedSoundPtr;
LoadedSound * *streamLoadedSoundPtr;
LoadedSound * *outLoadedSoundPtr;
PrimedSound *varPrimedSound;
PrimedSound *streamPrimedSound;
PrimedSound *outPrimedSound;
PrimedSound * *varPrimedSoundPtr;
PrimedSound * *streamPrimedSoundPtr;
PrimedSound * *outPrimedSoundPtr;
StreamedSound *varStreamedSound;
StreamedSound *streamStreamedSound;
StreamedSound *outStreamedSound;
extern SoundFile *varSoundFile;
SoundFileRef *varSoundFileRef;
SoundFileRef *streamSoundFileRef;
SoundFileRef *outSoundFileRef;
SoundFile *varSoundFile;
SoundFile *streamSoundFile;
SoundFile *outSoundFile;
snd_alias_t *varsnd_alias_t;
snd_alias_t *streamsnd_alias_t;
snd_alias_t *outsnd_alias_t;
snd_alias_list_t *varsnd_alias_list_t;
snd_alias_list_t *streamsnd_alias_list_t;
snd_alias_list_t *outsnd_alias_list_t;
snd_alias_list_t * *varsnd_alias_list_ptr;
snd_alias_list_t * *streamsnd_alias_list_ptr;
snd_alias_list_t * *outsnd_alias_list_ptr;
snd_alias_list_name *varsnd_alias_list_name;
snd_alias_list_name *streamsnd_alias_list_name;
snd_alias_list_name *outsnd_alias_list_name;

static byte *AllocSave_char_align_2048();
static void Save_char_align_2048Array( bool atStreamStart, int count );
static void Mark_char_align_2048Array( bool atStreamStart, int count );
static StreamFileName *AllocSave_StreamFileName();
static void Mark_StreamFileName( bool atStreamStart );
static LoadedSound *AllocSave_LoadedSound();
static LoadedSound * *AllocSave_LoadedSoundPtr();
static PrimedSound *AllocSave_PrimedSound();
static PrimedSound * *AllocSave_PrimedSoundPtr();
static StreamedSound *AllocSave_StreamedSound();
static void Mark_SoundFileRef( bool atStreamStart );
static SoundFile *AllocSave_SoundFile();
static snd_alias_t *AllocSave_snd_alias_t();
static snd_alias_list_t *AllocSave_snd_alias_list_t();
static snd_alias_list_t * *AllocSave_snd_alias_list_ptr();
static snd_alias_list_name *AllocSave_snd_alias_list_name();
static void Save_snd_alias_list_name( bool atStreamStart );
static void Mark_snd_alias_list_name( bool atStreamStart );

static void Mark_StreamFileName( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varStreamFileName, sizeof( StreamFileName ) );
	varXString = &varStreamFileName->dir;
	Mark_XString( false );
	varXString = &varStreamFileName->name;
	Mark_XString( false );
}

void Save_StreamFileName( bool atStreamStart )
{
	Save_Stream( atStreamStart, varStreamFileName, sizeof( StreamFileName ), (void **)&outStreamFileName );
	varuint = &varStreamFileName->fileIndex;
	streamuint = &streamStreamFileName->fileIndex;
	outuint = &outStreamFileName->fileIndex;
	Save_uint( false );
	varXString = &varStreamFileName->dir;
	streamXString = &streamStreamFileName->dir;
	outXString = &outStreamFileName->dir;
	Save_XString( false );
	varXString = &varStreamFileName->name;
	streamXString = &streamStreamFileName->name;
	outXString = &outStreamFileName->name;
	Save_XString( false );
}

void Save_LoadedSound( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_LOADED_SOUND, varLoadedSound );
	Save_Stream( atStreamStart, varLoadedSound, sizeof( LoadedSound ), (void **)&outLoadedSound );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varLoadedSound->name;
	streamXString = &streamLoadedSound->name;
	outXString = &outLoadedSound->name;
	Save_XString( false );
	varXA2Sound = &varLoadedSound->sound;
	streamXA2Sound = &streamLoadedSound->sound;
	outXA2Sound = &outLoadedSound->sound;
	Save_XA2Sound( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static byte *AllocSave_char_align_2048()
{
	return reinterpret_cast< byte * >( DB_AllocStreamPos( 2047 ) );
}

static void Save_char_align_2048Array( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varchar_align_2048, count * sizeof( byte ), (void **)&outchar_align_2048 );
}

void Save_PrimedSound( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPrimedSound, sizeof( PrimedSound ), (void **)&outPrimedSound );
	varXString = &varPrimedSound->name;
	streamXString = &streamPrimedSound->name;
	outXString = &outPrimedSound->name;
	Save_XString( false );
	DB_PushStreamPos( XFILE_BLOCK_LARGE );
	if ( varPrimedSound->buffer )
	{
		assert( !DB_FindStreamData( varPrimedSound->buffer ) );
		outPrimedSound->buffer = AllocSave_char_align_2048();
		varchar_align_2048 = varPrimedSound->buffer;
		streamchar_align_2048 = outPrimedSound->buffer;
		DB_AddStreamPointer( varPrimedSound->buffer, outPrimedSound->buffer );
		outPrimedSound->buffer = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_char_align_2048Array( true, varPrimedSound->size );
	}
	DB_PopStreamPos();
	varuint = &varPrimedSound->size;
	streamuint = &streamPrimedSound->size;
	outuint = &outPrimedSound->size;
	Save_uint( false );
}

static PrimedSound *AllocSave_PrimedSound()
{
	return reinterpret_cast< PrimedSound * >( DB_AllocStreamPos( 3 ) );
}

void Save_PrimedSoundPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPrimedSoundPtr, sizeof( PrimedSound * ), (void **)&outPrimedSoundPtr );
	if ( *varPrimedSoundPtr )
	{
		*outPrimedSoundPtr = reinterpret_cast< PrimedSound * >( DB_FindStreamData( *varPrimedSoundPtr ) );
		assert( *outPrimedSoundPtr != reinterpret_cast< PrimedSound * >( 0xFFFFFFFF ) );
		if ( !*outPrimedSoundPtr )
		{
			*outPrimedSoundPtr = AllocSave_PrimedSound();
			varPrimedSound = *varPrimedSoundPtr;
			streamPrimedSound = *outPrimedSoundPtr;
			DB_AddStreamPointer( *varPrimedSoundPtr, *outPrimedSoundPtr );
			*outPrimedSoundPtr = reinterpret_cast< PrimedSound * >( 0xFFFFFFFF );
			Save_PrimedSound( true );
		}
	}
}

static LoadedSound *AllocSave_LoadedSound()
{
	return reinterpret_cast< LoadedSound * >( DB_AllocStreamPos( 3 ) );
}

void Save_LoadedSoundPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varLoadedSoundPtr, sizeof( LoadedSound * ), (void **)&outLoadedSoundPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varLoadedSoundPtr )
	{
		*outLoadedSoundPtr = reinterpret_cast< LoadedSound * >( DB_FindStreamData( *varLoadedSoundPtr ) );
		assert( *outLoadedSoundPtr != reinterpret_cast< LoadedSound * >( 0xFFFFFFFF ) );
		if ( !*outLoadedSoundPtr )
		{
			*outLoadedSoundPtr = AllocSave_LoadedSound();
			varLoadedSound = *varLoadedSoundPtr;
			streamLoadedSound = *outLoadedSoundPtr;
			DB_AddStreamData( *varLoadedSoundPtr, DB_ConvertPointerToAlias( streamLoadedSoundPtr, reinterpret_cast< unsigned int * >( outLoadedSoundPtr ) ) );
			Save_LoadedSound( true );
		}
	}
	DB_PopStreamPos();
}

void Save_StreamedSound( bool atStreamStart )
{
	Save_Stream( atStreamStart, varStreamedSound, sizeof( StreamedSound ), (void **)&outStreamedSound );
	varStreamFileName = &varStreamedSound->filename;
	streamStreamFileName = &streamStreamedSound->filename;
	outStreamFileName = &outStreamedSound->filename;
	Save_StreamFileName( false );
	varPrimedSoundPtr = &varStreamedSound->primed;
	streamPrimedSoundPtr = &streamStreamedSound->primed;
	outPrimedSoundPtr = &outStreamedSound->primed;
	Save_PrimedSoundPtr( false );
}

void Save_SoundFileRef( bool atStreamStart )
{
	if ( varSoundFile->type == 1 )
	{
		varLoadedSoundPtr = &varSoundFileRef->loadSnd;
		streamLoadedSoundPtr = &streamSoundFileRef->loadSnd;
		outLoadedSoundPtr = &outSoundFileRef->loadSnd;
		Save_LoadedSoundPtr( atStreamStart );
	}
	else
	{
		varStreamedSound = &varSoundFileRef->streamSnd;
		streamStreamedSound = &streamSoundFileRef->streamSnd;
		outStreamedSound = &outSoundFileRef->streamSnd;
		Save_StreamedSound( atStreamStart );
	}
}

void Save_SoundFile( bool atStreamStart )
{
	Save_Stream( atStreamStart, varSoundFile, sizeof( SoundFile ), (void **)&outSoundFile );
	varSoundFileRef = &varSoundFile->u;
	streamSoundFileRef = &streamSoundFile->u;
	outSoundFileRef = &outSoundFile->u;
	Save_SoundFileRef( false );
}

static SoundFile *AllocSave_SoundFile()
{
	return reinterpret_cast< SoundFile * >( DB_AllocStreamPos( 3 ) );
}

void Save_snd_alias_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_alias_t, sizeof( snd_alias_t ), (void **)&outsnd_alias_t );
	varXString = &varsnd_alias_t->aliasName;
	streamXString = &streamsnd_alias_t->aliasName;
	outXString = &outsnd_alias_t->aliasName;
	Save_XString( false );
	varint = &varsnd_alias_t->id;
	streamint = &streamsnd_alias_t->id;
	outint = &outsnd_alias_t->id;
	Save_int( false );
	varXString = &varsnd_alias_t->subtitle;
	streamXString = &streamsnd_alias_t->subtitle;
	outXString = &outsnd_alias_t->subtitle;
	Save_XString( false );
	varXString = &varsnd_alias_t->secondaryAliasName;
	streamXString = &streamsnd_alias_t->secondaryAliasName;
	outXString = &outsnd_alias_t->secondaryAliasName;
	Save_XString( false );
	varXString = &varsnd_alias_t->chainAliasName;
	streamXString = &streamsnd_alias_t->chainAliasName;
	outXString = &outsnd_alias_t->chainAliasName;
	Save_XString( false );
	if ( varsnd_alias_t->soundFile )
	{
		outsnd_alias_t->soundFile = reinterpret_cast< SoundFile * >( DB_FindStreamData( varsnd_alias_t->soundFile ) );
		assert( outsnd_alias_t->soundFile != reinterpret_cast< SoundFile * >( 0xFFFFFFFF ) );
		if ( !outsnd_alias_t->soundFile )
		{
			outsnd_alias_t->soundFile = AllocSave_SoundFile();
			varSoundFile = varsnd_alias_t->soundFile;
			streamSoundFile = outsnd_alias_t->soundFile;
			DB_AddStreamPointer( varsnd_alias_t->soundFile, outsnd_alias_t->soundFile );
			outsnd_alias_t->soundFile = reinterpret_cast< SoundFile * >( 0xFFFFFFFF );
			Save_SoundFile( true );
		}
	}
	varint = &varsnd_alias_t->sequence;
	streamint = &streamsnd_alias_t->sequence;
	outint = &outsnd_alias_t->sequence;
	Save_int( false );
	varfloat = &varsnd_alias_t->volMin;
	streamfloat = &streamsnd_alias_t->volMin;
	outfloat = &outsnd_alias_t->volMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->volMax;
	streamfloat = &streamsnd_alias_t->volMax;
	outfloat = &outsnd_alias_t->volMax;
	Save_float( false );
	varfloat = &varsnd_alias_t->pitchMin;
	streamfloat = &streamsnd_alias_t->pitchMin;
	outfloat = &outsnd_alias_t->pitchMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->pitchMax;
	streamfloat = &streamsnd_alias_t->pitchMax;
	outfloat = &outsnd_alias_t->pitchMax;
	Save_float( false );
	varfloat = &varsnd_alias_t->distMin;
	streamfloat = &streamsnd_alias_t->distMin;
	outfloat = &outsnd_alias_t->distMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->distMax;
	streamfloat = &streamsnd_alias_t->distMax;
	outfloat = &outsnd_alias_t->distMax;
	Save_float( false );
	varfloat = &varsnd_alias_t->distReverbMax;
	streamfloat = &streamsnd_alias_t->distReverbMax;
	outfloat = &outsnd_alias_t->distReverbMax;
	Save_float( false );
	varint = &varsnd_alias_t->flags;
	streamint = &streamsnd_alias_t->flags;
	outint = &outsnd_alias_t->flags;
	Save_int( false );
	varfloat = &varsnd_alias_t->slavePercentage;
	streamfloat = &streamsnd_alias_t->slavePercentage;
	outfloat = &outsnd_alias_t->slavePercentage;
	Save_float( false );
	varfloat = &varsnd_alias_t->probability;
	streamfloat = &streamsnd_alias_t->probability;
	outfloat = &outsnd_alias_t->probability;
	Save_float( false );
	varfloat = &varsnd_alias_t->lfePercentage;
	streamfloat = &streamsnd_alias_t->lfePercentage;
	outfloat = &outsnd_alias_t->lfePercentage;
	Save_float( false );
	varfloat = &varsnd_alias_t->centerPercentage;
	streamfloat = &streamsnd_alias_t->centerPercentage;
	outfloat = &outsnd_alias_t->centerPercentage;
	Save_float( false );
	varint = &varsnd_alias_t->startDelay;
	streamint = &streamsnd_alias_t->startDelay;
	outint = &outsnd_alias_t->startDelay;
	Save_int( false );
	varint = &varsnd_alias_t->volumeFalloffCurve;
	streamint = &streamsnd_alias_t->volumeFalloffCurve;
	outint = &outsnd_alias_t->volumeFalloffCurve;
	Save_int( false );
	varint = &varsnd_alias_t->reverbFalloffCurve;
	streamint = &streamsnd_alias_t->reverbFalloffCurve;
	outint = &outsnd_alias_t->reverbFalloffCurve;
	Save_int( false );
	varint = &varsnd_alias_t->volumeMinFalloffCurve;
	streamint = &streamsnd_alias_t->volumeMinFalloffCurve;
	outint = &outsnd_alias_t->volumeMinFalloffCurve;
	Save_int( false );
	varint = &varsnd_alias_t->reverbMinFalloffCurve;
	streamint = &streamsnd_alias_t->reverbMinFalloffCurve;
	outint = &outsnd_alias_t->reverbMinFalloffCurve;
	Save_int( false );
	varfloat = &varsnd_alias_t->envelopMin;
	streamfloat = &streamsnd_alias_t->envelopMin;
	outfloat = &outsnd_alias_t->envelopMin;
	Save_float( false );
	varfloat = &varsnd_alias_t->envelopMax;
	streamfloat = &streamsnd_alias_t->envelopMax;
	outfloat = &outsnd_alias_t->envelopMax;
	Save_float( false );
	varfloat = &varsnd_alias_t->envelopPercentage;
	streamfloat = &streamsnd_alias_t->envelopPercentage;
	outfloat = &outsnd_alias_t->envelopPercentage;
	Save_float( false );
	varfloat = &varsnd_alias_t->minPriority;
	streamfloat = &streamsnd_alias_t->minPriority;
	outfloat = &outsnd_alias_t->minPriority;
	Save_float( false );
	varfloat = &varsnd_alias_t->maxPriority;
	streamfloat = &streamsnd_alias_t->maxPriority;
	outfloat = &outsnd_alias_t->maxPriority;
	Save_float( false );
	varfloat = &varsnd_alias_t->minPriorityThreshold;
	streamfloat = &streamsnd_alias_t->minPriorityThreshold;
	outfloat = &outsnd_alias_t->minPriorityThreshold;
	Save_float( false );
	varfloat = &varsnd_alias_t->maxPriorityThreshold;
	streamfloat = &streamsnd_alias_t->maxPriorityThreshold;
	outfloat = &outsnd_alias_t->maxPriorityThreshold;
	Save_float( false );
	varint = &varsnd_alias_t->speakerMap;
	streamint = &streamsnd_alias_t->speakerMap;
	outint = &outsnd_alias_t->speakerMap;
	Save_int( false );
	varfloat = &varsnd_alias_t->cylInnerRadius;
	streamfloat = &streamsnd_alias_t->cylInnerRadius;
	outfloat = &outsnd_alias_t->cylInnerRadius;
	Save_float( false );
	varfloat = &varsnd_alias_t->cylOuterRadius;
	streamfloat = &streamsnd_alias_t->cylOuterRadius;
	outfloat = &outsnd_alias_t->cylOuterRadius;
	Save_float( false );
	varfloat = &varsnd_alias_t->cylOuterLevel;
	streamfloat = &streamsnd_alias_t->cylOuterLevel;
	outfloat = &outsnd_alias_t->cylOuterLevel;
	Save_float( false );
	varfloat = &varsnd_alias_t->reverbSend;
	streamfloat = &streamsnd_alias_t->reverbSend;
	outfloat = &outsnd_alias_t->reverbSend;
	Save_float( false );
	varint = &varsnd_alias_t->limitCount;
	streamint = &streamsnd_alias_t->limitCount;
	outint = &outsnd_alias_t->limitCount;
	Save_int( false );
	varsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &varsnd_alias_t->limitType );
	streamsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &streamsnd_alias_t->limitType );
	outsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &outsnd_alias_t->limitType );
	Save_snd_limit_type_t( false );
	varint = &varsnd_alias_t->entityLimitCount;
	streamint = &streamsnd_alias_t->entityLimitCount;
	outint = &outsnd_alias_t->entityLimitCount;
	Save_int( false );
	varsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &varsnd_alias_t->entityLimitType );
	streamsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &streamsnd_alias_t->entityLimitType );
	outsnd_limit_type_t = reinterpret_cast< SndCurveType * >( &outsnd_alias_t->entityLimitType );
	Save_snd_limit_type_t( false );
	varfloat = &varsnd_alias_t->teamVolMod;
	streamfloat = &streamsnd_alias_t->teamVolMod;
	outfloat = &outsnd_alias_t->teamVolMod;
	Save_float( false );
	varfloat = &varsnd_alias_t->teamPitchMod;
	streamfloat = &streamsnd_alias_t->teamPitchMod;
	outfloat = &outsnd_alias_t->teamPitchMod;
	Save_float( false );
	varsnd_randomize_type_t = reinterpret_cast< SndPanType * >( &varsnd_alias_t->randomizeType );
	streamsnd_randomize_type_t = reinterpret_cast< SndPanType * >( &streamsnd_alias_t->randomizeType );
	outsnd_randomize_type_t = reinterpret_cast< SndPanType * >( &outsnd_alias_t->randomizeType );
	Save_snd_randomize_type_t( false );
	varfloat = &varsnd_alias_t->occlusionLevel;
	streamfloat = &streamsnd_alias_t->occlusionLevel;
	outfloat = &outsnd_alias_t->occlusionLevel;
	Save_float( false );
	varfloat = &varsnd_alias_t->occlusionWetDry;
	streamfloat = &streamsnd_alias_t->occlusionWetDry;
	outfloat = &outsnd_alias_t->occlusionWetDry;
	Save_float( false );
	varfloat = &varsnd_alias_t->moveTime;
	streamfloat = &streamsnd_alias_t->moveTime;
	outfloat = &outsnd_alias_t->moveTime;
	Save_float( false );
}

void Save_snd_alias_tArray( bool atStreamStart, int count )
{
	snd_alias_t *var;
	snd_alias_t *stream;
	snd_alias_t *out;
	int i;

	Save_Stream( atStreamStart, varsnd_alias_t, count * sizeof( snd_alias_t ), (void **)&outsnd_alias_t );
	var = varsnd_alias_t;
	stream = streamsnd_alias_t;
	out = outsnd_alias_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_t = var;
		streamsnd_alias_t = stream;
		outsnd_alias_t = out;
		Save_snd_alias_t( false );
		++var;
		++stream;
		++out;
	}
}

static snd_alias_t *AllocSave_snd_alias_t()
{
	return reinterpret_cast< snd_alias_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_snd_alias_list_t( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_SOUND, varsnd_alias_list_t );
	Save_Stream( atStreamStart, varsnd_alias_list_t, sizeof( snd_alias_list_t ), (void **)&outsnd_alias_list_t );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varsnd_alias_list_t->aliasName;
	streamXString = &streamsnd_alias_list_t->aliasName;
	outXString = &outsnd_alias_list_t->aliasName;
	Save_XString( false );
	if ( varsnd_alias_list_t->head )
	{
		outsnd_alias_list_t->head = reinterpret_cast< snd_alias_t * >( DB_FindStreamData( varsnd_alias_list_t->head ) );
		assert( outsnd_alias_list_t->head != reinterpret_cast< snd_alias_t * >( 0xFFFFFFFF ) );
		if ( !outsnd_alias_list_t->head )
		{
			outsnd_alias_list_t->head = AllocSave_snd_alias_t();
			varsnd_alias_t = varsnd_alias_list_t->head;
			streamsnd_alias_t = outsnd_alias_list_t->head;
			DB_AddStreamPointer( varsnd_alias_list_t->head, outsnd_alias_list_t->head );
			outsnd_alias_list_t->head = reinterpret_cast< snd_alias_t * >( 0xFFFFFFFF );
			Save_snd_alias_tArray( true, varsnd_alias_list_t->count );
		}
	}
	varint = &varsnd_alias_list_t->count;
	streamint = &streamsnd_alias_list_t->count;
	outint = &outsnd_alias_list_t->count;
	Save_int( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static snd_alias_list_t *AllocSave_snd_alias_list_t()
{
	return reinterpret_cast< snd_alias_list_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_snd_alias_list_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_alias_list_ptr, sizeof( snd_alias_list_t * ), (void **)&outsnd_alias_list_ptr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varsnd_alias_list_ptr )
	{
		*outsnd_alias_list_ptr = reinterpret_cast< snd_alias_list_t * >( DB_FindStreamData( *varsnd_alias_list_ptr ) );
		assert( *outsnd_alias_list_ptr != reinterpret_cast< snd_alias_list_t * >( 0xFFFFFFFF ) );
		if ( !*outsnd_alias_list_ptr )
		{
			*outsnd_alias_list_ptr = AllocSave_snd_alias_list_t();
			varsnd_alias_list_t = *varsnd_alias_list_ptr;
			streamsnd_alias_list_t = *outsnd_alias_list_ptr;
			DB_AddStreamData( *varsnd_alias_list_ptr, DB_ConvertPointerToAlias( streamsnd_alias_list_ptr, reinterpret_cast< unsigned int * >( outsnd_alias_list_ptr ) ) );
			Save_snd_alias_list_t( true );
		}
	}
	DB_PopStreamPos();
}

static void Save_snd_alias_list_name( bool atStreamStart )
{
	Save_Stream( atStreamStart, varsnd_alias_list_name, sizeof( snd_alias_list_name ), (void **)&outsnd_alias_list_name );
	Save_snd_alias_list_nameCustom( varsnd_alias_list_name, outsnd_alias_list_name );
}

void Save_snd_alias_list_nameArray( bool atStreamStart, int count )
{
	snd_alias_list_name *var;
	snd_alias_list_name *stream;
	snd_alias_list_name *out;
	int i;

	Save_Stream( atStreamStart, varsnd_alias_list_name, count * sizeof( snd_alias_list_name ), (void **)&outsnd_alias_list_name );
	var = varsnd_alias_list_name;
	stream = streamsnd_alias_list_name;
	out = outsnd_alias_list_name;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_list_name = var;
		streamsnd_alias_list_name = stream;
		outsnd_alias_list_name = out;
		Save_snd_alias_list_name( false );
		++var;
		++stream;
		++out;
	}
}

void Mark_LoadedSound( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varLoadedSound, sizeof( LoadedSound ) );
	varXString = &varLoadedSound->name;
	Mark_XString( false );
	varXA2Sound = &varLoadedSound->sound;
	Mark_XA2Sound( false );
}

static void Mark_char_align_2048Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varchar_align_2048, count * sizeof( byte ) );
}

void Mark_PrimedSound( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPrimedSound, sizeof( PrimedSound ) );
	varXString = &varPrimedSound->name;
	Mark_XString( false );
	if ( varPrimedSound->buffer )
	{
		varchar_align_2048 = varPrimedSound->buffer;
		DB_AddStreamData( varPrimedSound->buffer, 0xFFFFFFFF );
		Mark_char_align_2048Array( true, varPrimedSound->size );
	}
}

void Mark_PrimedSoundPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPrimedSoundPtr, sizeof( PrimedSound * ) );
	if ( *varPrimedSoundPtr )
	{
		if ( !DB_FindStreamData( *varPrimedSoundPtr ) )
		{
			varPrimedSound = *varPrimedSoundPtr;
			DB_AddStreamData( *varPrimedSoundPtr, 0xFFFFFFFF );
			Mark_PrimedSound( true );
		}
	}
}

void Mark_LoadedSoundPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varLoadedSoundPtr, sizeof( LoadedSound * ) );
	if ( *varLoadedSoundPtr )
	{
		if ( !DB_FindStreamData( *varLoadedSoundPtr ) )
		{
			varLoadedSound = *varLoadedSoundPtr;
			DB_AddStreamData( *varLoadedSoundPtr, 0xFFFFFFFF );
			Mark_LoadedSound( true );
		}
	}
}

void Mark_StreamedSound( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varStreamedSound, sizeof( StreamedSound ) );
	varStreamFileName = &varStreamedSound->filename;
	Mark_StreamFileName( false );
	varPrimedSoundPtr = &varStreamedSound->primed;
	Mark_PrimedSoundPtr( false );
}

static void Mark_SoundFileRef( bool atStreamStart )
{
	if ( varSoundFile->type == 1 )
	{
		varLoadedSoundPtr = &varSoundFileRef->loadSnd;
		Mark_LoadedSoundPtr( atStreamStart );
	}
	else
	{
		varStreamedSound = &varSoundFileRef->streamSnd;
		Mark_StreamedSound( atStreamStart );
	}
}

void Mark_SoundFile( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varSoundFile, sizeof( SoundFile ) );
	varSoundFileRef = &varSoundFile->u;
	Mark_SoundFileRef( false );
}

void Mark_snd_alias_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_t, sizeof( snd_alias_t ) );
	varXString = &varsnd_alias_t->aliasName;
	Mark_XString( false );
	varXString = &varsnd_alias_t->subtitle;
	Mark_XString( false );
	varXString = &varsnd_alias_t->secondaryAliasName;
	Mark_XString( false );
	varXString = &varsnd_alias_t->chainAliasName;
	Mark_XString( false );
	if ( varsnd_alias_t->soundFile )
	{
		if ( !DB_FindStreamData( varsnd_alias_t->soundFile ) )
		{
			varSoundFile = varsnd_alias_t->soundFile;
			DB_AddStreamData( varsnd_alias_t->soundFile, 0xFFFFFFFF );
			Mark_SoundFile( true );
		}
	}
}

void Mark_snd_alias_tArray( bool atStreamStart, int count )
{
	snd_alias_t *var;
	int i;

	Mark_Stream( atStreamStart, varsnd_alias_t, count * sizeof( snd_alias_t ) );
	var = varsnd_alias_t;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_t = var;
		Mark_snd_alias_t( false );
		++var;
	}
}

void Mark_snd_alias_list_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_list_t, sizeof( snd_alias_list_t ) );
	varXString = &varsnd_alias_list_t->aliasName;
	Mark_XString( false );
	if ( varsnd_alias_list_t->head )
	{
		if ( !DB_FindStreamData( varsnd_alias_list_t->head ) )
		{
			varsnd_alias_t = varsnd_alias_list_t->head;
			DB_AddStreamData( varsnd_alias_list_t->head, 0xFFFFFFFF );
			Mark_snd_alias_tArray( true, varsnd_alias_list_t->count );
		}
	}
}

void Mark_snd_alias_list_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_list_ptr, sizeof( snd_alias_list_t * ) );
	if ( *varsnd_alias_list_ptr )
	{
		if ( !DB_FindStreamData( *varsnd_alias_list_ptr ) )
		{
			varsnd_alias_list_t = *varsnd_alias_list_ptr;
			DB_AddStreamData( *varsnd_alias_list_ptr, 0xFFFFFFFF );
			Mark_snd_alias_list_t( true );
		}
	}
}

static void Mark_snd_alias_list_name( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varsnd_alias_list_name, sizeof( snd_alias_list_name ) );
	Mark_snd_alias_list_nameCustom( varsnd_alias_list_name );
}

void Mark_snd_alias_list_nameArray( bool atStreamStart, int count )
{
	snd_alias_list_name *var;
	int i;

	Mark_Stream( atStreamStart, varsnd_alias_list_name, count * sizeof( snd_alias_list_name ) );
	var = varsnd_alias_list_name;
	for ( i = 0; i < count; ++i )
	{
		varsnd_alias_list_name = var;
		Mark_snd_alias_list_name( false );
		++var;
	}
}

static StreamFileName *AllocSave_StreamFileName()
{
	return reinterpret_cast< StreamFileName * >( DB_AllocStreamPos( 3 ) );
}

static LoadedSound * *AllocSave_LoadedSoundPtr()
{
	return reinterpret_cast< LoadedSound * * >( DB_AllocStreamPos( 3 ) );
}

static PrimedSound * *AllocSave_PrimedSoundPtr()
{
	return reinterpret_cast< PrimedSound * * >( DB_AllocStreamPos( 3 ) );
}

static StreamedSound *AllocSave_StreamedSound()
{
	return reinterpret_cast< StreamedSound * >( DB_AllocStreamPos( 3 ) );
}

static snd_alias_list_t * *AllocSave_snd_alias_list_ptr()
{
	return reinterpret_cast< snd_alias_list_t * * >( DB_AllocStreamPos( 3 ) );
}

static snd_alias_list_name *AllocSave_snd_alias_list_name()
{
	return reinterpret_cast< snd_alias_list_name * >( DB_AllocStreamPos( 3 ) );
}

#endif
