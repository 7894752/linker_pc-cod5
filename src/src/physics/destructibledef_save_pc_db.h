/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef DESTRUCTIBLEDEF_SAVE_PC_DB_H
#define DESTRUCTIBLEDEF_SAVE_PC_DB_H
DestructiblePiece * *varDestructiblePiecePtr;
DestructiblePiece * *streamDestructiblePiecePtr;
DestructiblePiece * *outDestructiblePiecePtr;
DestructibleStage *varDestructibleModel;
DestructibleStage *streamDestructibleModel;
DestructibleStage *outDestructibleModel;
DestructiblePiece *varDestructiblePiece;
DestructiblePiece *streamDestructiblePiece;
DestructiblePiece *outDestructiblePiece;
DestructibleDef *varDestructibleDef;
DestructibleDef *streamDestructibleDef;
DestructibleDef *outDestructibleDef;
DestructibleDef * *varDestructibleDefPtr;
DestructibleDef * *streamDestructibleDefPtr;
DestructibleDef * *outDestructibleDefPtr;

static DestructibleStage *AllocSave_DestructibleModel();
static DestructiblePiece *AllocSave_DestructiblePiece();
static DestructibleDef *AllocSave_DestructibleDef();
static DestructibleDef * *AllocSave_DestructibleDefPtr();

void Save_DestructibleModel( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDestructibleModel, sizeof( DestructibleStage ), (void **)&outDestructibleModel );
	varXModelPtr = &varDestructibleModel->model;
	streamXModelPtr = &streamDestructibleModel->model;
	outXModelPtr = &outDestructibleModel->model;
	Save_XModelPtr( false );
	varfloat = &varDestructibleModel->breakHealth;
	streamfloat = &streamDestructibleModel->breakHealth;
	outfloat = &outDestructibleModel->breakHealth;
	Save_float( false );
	varuint = &varDestructibleModel->flags;
	streamuint = &streamDestructibleModel->flags;
	outuint = &outDestructibleModel->flags;
	Save_uint( false );
	varFxEffectDefHandle = &varDestructibleModel->breakEffect;
	streamFxEffectDefHandle = &streamDestructibleModel->breakEffect;
	outFxEffectDefHandle = &outDestructibleModel->breakEffect;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varDestructibleModel->breakSound;
	streamsnd_alias_list_name = &streamDestructibleModel->breakSound;
	outsnd_alias_list_name = &outDestructibleModel->breakSound;
	Save_snd_alias_list_name( false );
	varXString = &varDestructibleModel->breakNotify;
	streamXString = &streamDestructibleModel->breakNotify;
	outXString = &outDestructibleModel->breakNotify;
	Save_XString( false );
	varXString = &varDestructibleModel->loopSound;
	streamXString = &streamDestructibleModel->loopSound;
	outXString = &outDestructibleModel->loopSound;
	Save_XString( false );
	varXModelPtr = varDestructibleModel->spawnModel;
	streamXModelPtr = streamDestructibleModel->spawnModel;
	outXModelPtr = outDestructibleModel->spawnModel;
	Save_XModelPtrArray( false, 3 );
}

void Save_DestructibleModelArray( bool atStreamStart, int count )
{
	DestructibleStage *var;
	DestructibleStage *stream;
	DestructibleStage *out;
	int i;

	Save_Stream( atStreamStart, varDestructibleModel, count * sizeof( DestructibleStage ), (void **)&outDestructibleModel );
	var = varDestructibleModel;
	stream = streamDestructibleModel;
	out = outDestructibleModel;
	for ( i = 0; i < count; ++i )
	{
		varDestructibleModel = var;
		streamDestructibleModel = stream;
		outDestructibleModel = out;
		Save_DestructibleModel( false );
		++var;
		++stream;
		++out;
	}
}

void Save_DestructiblePiece( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDestructiblePiece, sizeof( DestructiblePiece ), (void **)&outDestructiblePiece );
	varDestructibleModel = varDestructiblePiece->stages;
	streamDestructibleModel = streamDestructiblePiece->stages;
	outDestructibleModel = outDestructiblePiece->stages;
	Save_DestructibleModelArray( false, 5 );
	varXString = &varDestructiblePiece->attachBoneName;
	streamXString = &streamDestructiblePiece->attachBoneName;
	outXString = &outDestructiblePiece->attachBoneName;
	Save_XString( false );
	varScriptString = &varDestructiblePiece->attachBone;
	streamScriptString = &streamDestructiblePiece->attachBone;
	outScriptString = &outDestructiblePiece->attachBone;
	Save_ScriptString( false );
	varfloat = &varDestructiblePiece->parentDamage;
	streamfloat = &streamDestructiblePiece->parentDamage;
	outfloat = &outDestructiblePiece->parentDamage;
	Save_float( false );
	varfloat = &varDestructiblePiece->bulletDamageScale;
	streamfloat = &streamDestructiblePiece->bulletDamageScale;
	outfloat = &outDestructiblePiece->bulletDamageScale;
	Save_float( false );
	varfloat = &varDestructiblePiece->explosiveDamageScale;
	streamfloat = &streamDestructiblePiece->explosiveDamageScale;
	outfloat = &outDestructiblePiece->explosiveDamageScale;
	Save_float( false );
	varfloat = &varDestructiblePiece->damageEntity;
	streamfloat = &streamDestructiblePiece->damageEntity;
	outfloat = &outDestructiblePiece->damageEntity;
	Save_float( false );
	varPhysConstraintsPtr = &varDestructiblePiece->physConstraint;
	streamPhysConstraintsPtr = &streamDestructiblePiece->physConstraint;
	outPhysConstraintsPtr = &outDestructiblePiece->physConstraint;
	Save_PhysConstraintsPtr( false );
	varint = &varDestructiblePiece->health;
	streamint = &streamDestructiblePiece->health;
	outint = &outDestructiblePiece->health;
	Save_int( false );
	varsnd_alias_list_name = &varDestructiblePiece->damageSound;
	streamsnd_alias_list_name = &streamDestructiblePiece->damageSound;
	outsnd_alias_list_name = &outDestructiblePiece->damageSound;
	Save_snd_alias_list_name( false );
	varFxEffectDefHandle = &varDestructiblePiece->burnEffect;
	streamFxEffectDefHandle = &streamDestructiblePiece->burnEffect;
	outFxEffectDefHandle = &outDestructiblePiece->burnEffect;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varDestructiblePiece->burnSound;
	streamsnd_alias_list_name = &streamDestructiblePiece->burnSound;
	outsnd_alias_list_name = &outDestructiblePiece->burnSound;
	Save_snd_alias_list_name( false );
	varScriptString = &varDestructiblePiece->pieceLabel;
	streamScriptString = &streamDestructiblePiece->pieceLabel;
	outScriptString = &outDestructiblePiece->pieceLabel;
	Save_ScriptString( false );
}

void Save_DestructiblePieceArray( bool atStreamStart, int count )
{
	DestructiblePiece *var;
	DestructiblePiece *stream;
	DestructiblePiece *out;
	int i;

	Save_Stream( atStreamStart, varDestructiblePiece, count * sizeof( DestructiblePiece ), (void **)&outDestructiblePiece );
	var = varDestructiblePiece;
	stream = streamDestructiblePiece;
	out = outDestructiblePiece;
	for ( i = 0; i < count; ++i )
	{
		varDestructiblePiece = var;
		streamDestructiblePiece = stream;
		outDestructiblePiece = out;
		Save_DestructiblePiece( false );
		++var;
		++stream;
		++out;
	}
}

void Save_DestructibleDef( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_DESTRUCTIBLEDEF, varDestructibleDef );
	Save_Stream( atStreamStart, varDestructibleDef, sizeof( DestructibleDef ), (void **)&outDestructibleDef );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varDestructibleDef->name;
	streamXString = &streamDestructibleDef->name;
	outXString = &outDestructibleDef->name;
	Save_XString( false );
	varXModelPtr = &varDestructibleDef->model;
	streamXModelPtr = &streamDestructibleDef->model;
	outXModelPtr = &outDestructibleDef->model;
	Save_XModelPtr( false );
	varint = &varDestructibleDef->numPieces;
	streamint = &streamDestructibleDef->numPieces;
	outint = &outDestructibleDef->numPieces;
	Save_int( false );
	if ( varDestructibleDef->pieces )
	{
		assert( !DB_FindStreamData( varDestructibleDef->pieces ) );
		outDestructibleDef->pieces = AllocSave_DestructiblePiece();
		varDestructiblePiece = varDestructibleDef->pieces;
		streamDestructiblePiece = outDestructibleDef->pieces;
		DB_AddStreamPointer( varDestructibleDef->pieces, outDestructibleDef->pieces );
		outDestructibleDef->pieces = reinterpret_cast< DestructiblePiece * >( 0xFFFFFFFF );
		Save_DestructiblePieceArray( true, varDestructibleDef->numPieces );
	}
	varqboolean = &varDestructibleDef->clientOnly;
	streamqboolean = &streamDestructibleDef->clientOnly;
	outqboolean = &outDestructibleDef->clientOnly;
	Save_qboolean( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_DestructibleDefPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDestructibleDefPtr, sizeof( DestructibleDef * ), (void **)&outDestructibleDefPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varDestructibleDefPtr )
	{
		*outDestructibleDefPtr = reinterpret_cast< DestructibleDef * >( DB_FindStreamData( *varDestructibleDefPtr ) );
		assert( *outDestructibleDefPtr != reinterpret_cast< DestructibleDef * >( 0xFFFFFFFF ) );
		if ( !*outDestructibleDefPtr )
		{
			*outDestructibleDefPtr = AllocSave_DestructibleDef();
			varDestructibleDef = *varDestructibleDefPtr;
			streamDestructibleDef = *outDestructibleDefPtr;
			DB_AddStreamData( *varDestructibleDefPtr, DB_ConvertPointerToAlias( streamDestructibleDefPtr, reinterpret_cast< unsigned int * >( outDestructibleDefPtr ) ) );
			Save_DestructibleDef( true );
		}
	}
	DB_PopStreamPos();
}

void Mark_DestructibleModel( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDestructibleModel, sizeof( DestructibleStage ) );
	varXModelPtr = &varDestructibleModel->model;
	Mark_XModelPtr( false );
	varFxEffectDefHandle = &varDestructibleModel->breakEffect;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varDestructibleModel->breakSound;
	Mark_snd_alias_list_name( false );
	varXString = &varDestructibleModel->breakNotify;
	Mark_XString( false );
	varXString = &varDestructibleModel->loopSound;
	Mark_XString( false );
	varXModelPtr = varDestructibleModel->spawnModel;
	Mark_XModelPtrArray( false, 3 );
}

void Mark_DestructibleModelArray( bool atStreamStart, int count )
{
	DestructibleStage *var;
	int i;

	Mark_Stream( atStreamStart, varDestructibleModel, count * sizeof( DestructibleStage ) );
	var = varDestructibleModel;
	for ( i = 0; i < count; ++i )
	{
		varDestructibleModel = var;
		Mark_DestructibleModel( false );
		++var;
	}
}

void Mark_DestructiblePiece( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDestructiblePiece, sizeof( DestructiblePiece ) );
	varDestructibleModel = varDestructiblePiece->stages;
	Mark_DestructibleModelArray( false, 5 );
	varXString = &varDestructiblePiece->attachBoneName;
	Mark_XString( false );
	varScriptString = &varDestructiblePiece->attachBone;
	Mark_ScriptString( false );
	varPhysConstraintsPtr = &varDestructiblePiece->physConstraint;
	Mark_PhysConstraintsPtr( false );
	varsnd_alias_list_name = &varDestructiblePiece->damageSound;
	Mark_snd_alias_list_name( false );
	varFxEffectDefHandle = &varDestructiblePiece->burnEffect;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varDestructiblePiece->burnSound;
	Mark_snd_alias_list_name( false );
	varScriptString = &varDestructiblePiece->pieceLabel;
	Mark_ScriptString( false );
}

void Mark_DestructiblePieceArray( bool atStreamStart, int count )
{
	DestructiblePiece *var;
	int i;

	Mark_Stream( atStreamStart, varDestructiblePiece, count * sizeof( DestructiblePiece ) );
	var = varDestructiblePiece;
	for ( i = 0; i < count; ++i )
	{
		varDestructiblePiece = var;
		Mark_DestructiblePiece( false );
		++var;
	}
}

void Mark_DestructibleDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDestructibleDef, sizeof( DestructibleDef ) );
	varXString = &varDestructibleDef->name;
	Mark_XString( false );
	varXModelPtr = &varDestructibleDef->model;
	Mark_XModelPtr( false );
	if ( varDestructibleDef->pieces )
	{
		varDestructiblePiece = varDestructibleDef->pieces;
		DB_AddStreamData( varDestructibleDef->pieces, 0xFFFFFFFF );
		Mark_DestructiblePieceArray( true, varDestructibleDef->numPieces );
	}
}

void Mark_DestructibleDefPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDestructibleDefPtr, sizeof( DestructibleDef * ) );
	if ( *varDestructibleDefPtr )
	{
		if ( !DB_FindStreamData( *varDestructibleDefPtr ) )
		{
			varDestructibleDef = *varDestructibleDefPtr;
			DB_AddStreamData( *varDestructibleDefPtr, 0xFFFFFFFF );
			Mark_DestructibleDef( true );
		}
	}
}

static DestructibleStage *AllocSave_DestructibleModel()
{
	return reinterpret_cast< DestructibleStage * >( DB_AllocStreamPos( 3 ) );
}

static DestructiblePiece *AllocSave_DestructiblePiece()
{
	return reinterpret_cast< DestructiblePiece * >( DB_AllocStreamPos( 3 ) );
}

static DestructibleDef *AllocSave_DestructibleDef()
{
	return reinterpret_cast< DestructibleDef * >( DB_AllocStreamPos( 3 ) );
}

static DestructibleDef * *AllocSave_DestructibleDefPtr()
{
	return reinterpret_cast< DestructibleDef * * >( DB_AllocStreamPos( 3 ) );
}

#endif
