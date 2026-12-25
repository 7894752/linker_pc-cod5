/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef PHYSCONSTRAINTS_SAVE_PC_DB_H
#define PHYSCONSTRAINTS_SAVE_PC_DB_H
void Save_ConstraintTypeEndian( ConstraintType *var, ConstraintType *out );
ConstraintType *varConstraintType;
ConstraintType *streamConstraintType;
ConstraintType *outConstraintType;
void Save_AttachPointTypeEndian( AttachPointType *var, AttachPointType *out );
AttachPointType *varAttachPointType;
AttachPointType *streamAttachPointType;
AttachPointType *outAttachPointType;
PhysConstraint *varPhysConstraint;
PhysConstraint *streamPhysConstraint;
PhysConstraint *outPhysConstraint;
PhysConstraints *varPhysConstraints;
PhysConstraints *streamPhysConstraints;
PhysConstraints *outPhysConstraints;
PhysConstraints * *varPhysConstraintsPtr;
PhysConstraints * *streamPhysConstraintsPtr;
PhysConstraints * *outPhysConstraintsPtr;

static ConstraintType *AllocSave_ConstraintType();
static void Save_ConstraintType( bool atStreamStart );
static void Mark_ConstraintType( bool atStreamStart );
static void Mark_ConstraintTypeArray( bool atStreamStart, int count );
static AttachPointType *AllocSave_AttachPointType();
static void Save_AttachPointType( bool atStreamStart );
static void Mark_AttachPointType( bool atStreamStart );
static void Mark_AttachPointTypeArray( bool atStreamStart, int count );
static PhysConstraint *AllocSave_PhysConstraint();
static PhysConstraints *AllocSave_PhysConstraints();
static PhysConstraints * *AllocSave_PhysConstraintsPtr();

void Save_PhysConstraint( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPhysConstraint, sizeof( PhysConstraint ), (void **)&outPhysConstraint );
	varScriptString = &varPhysConstraint->targetname;
	streamScriptString = &streamPhysConstraint->targetname;
	outScriptString = &outPhysConstraint->targetname;
	Save_ScriptString( false );
	varConstraintType = &varPhysConstraint->type;
	streamConstraintType = &streamPhysConstraint->type;
	outConstraintType = &outPhysConstraint->type;
	Save_ConstraintType( false );
	varAttachPointType = &varPhysConstraint->attach_point_type1;
	streamAttachPointType = &streamPhysConstraint->attach_point_type1;
	outAttachPointType = &outPhysConstraint->attach_point_type1;
	Save_AttachPointType( false );
	varint = &varPhysConstraint->target_index1;
	streamint = &streamPhysConstraint->target_index1;
	outint = &outPhysConstraint->target_index1;
	Save_int( false );
	varScriptString = &varPhysConstraint->target_ent1;
	streamScriptString = &streamPhysConstraint->target_ent1;
	outScriptString = &outPhysConstraint->target_ent1;
	Save_ScriptString( false );
	varXString = const_cast< XString * >( &varPhysConstraint->target_bone1 );
	streamXString = const_cast< XString * >( &streamPhysConstraint->target_bone1 );
	outXString = const_cast< XString * >( &outPhysConstraint->target_bone1 );
	Save_XString( false );
	varAttachPointType = &varPhysConstraint->attach_point_type2;
	streamAttachPointType = &streamPhysConstraint->attach_point_type2;
	outAttachPointType = &outPhysConstraint->attach_point_type2;
	Save_AttachPointType( false );
	varint = &varPhysConstraint->target_index2;
	streamint = &streamPhysConstraint->target_index2;
	outint = &outPhysConstraint->target_index2;
	Save_int( false );
	varScriptString = &varPhysConstraint->target_ent2;
	streamScriptString = &streamPhysConstraint->target_ent2;
	outScriptString = &outPhysConstraint->target_ent2;
	Save_ScriptString( false );
	varXString = const_cast< XString * >( &varPhysConstraint->target_bone2 );
	streamXString = const_cast< XString * >( &streamPhysConstraint->target_bone2 );
	outXString = const_cast< XString * >( &outPhysConstraint->target_bone2 );
	Save_XString( false );
	varvec3_t = &varPhysConstraint->offset;
	streamvec3_t = &streamPhysConstraint->offset;
	outvec3_t = &outPhysConstraint->offset;
	Save_vec3_t( false );
	varvec3_t = &varPhysConstraint->pos;
	streamvec3_t = &streamPhysConstraint->pos;
	outvec3_t = &outPhysConstraint->pos;
	Save_vec3_t( false );
	varvec3_t = &varPhysConstraint->pos2;
	streamvec3_t = &streamPhysConstraint->pos2;
	outvec3_t = &outPhysConstraint->pos2;
	Save_vec3_t( false );
	varvec3_t = &varPhysConstraint->dir;
	streamvec3_t = &streamPhysConstraint->dir;
	outvec3_t = &outPhysConstraint->dir;
	Save_vec3_t( false );
	varint = &varPhysConstraint->flags;
	streamint = &streamPhysConstraint->flags;
	outint = &outPhysConstraint->flags;
	Save_int( false );
	varint = &varPhysConstraint->timeout;
	streamint = &streamPhysConstraint->timeout;
	outint = &outPhysConstraint->timeout;
	Save_int( false );
	varint = &varPhysConstraint->min_health;
	streamint = &streamPhysConstraint->min_health;
	outint = &outPhysConstraint->min_health;
	Save_int( false );
	varint = &varPhysConstraint->max_health;
	streamint = &streamPhysConstraint->max_health;
	outint = &outPhysConstraint->max_health;
	Save_int( false );
	varfloat = &varPhysConstraint->distance;
	streamfloat = &streamPhysConstraint->distance;
	outfloat = &outPhysConstraint->distance;
	Save_float( false );
	varfloat = &varPhysConstraint->damp;
	streamfloat = &streamPhysConstraint->damp;
	outfloat = &outPhysConstraint->damp;
	Save_float( false );
	varfloat = &varPhysConstraint->power;
	streamfloat = &streamPhysConstraint->power;
	outfloat = &outPhysConstraint->power;
	Save_float( false );
	varvec3_t = &varPhysConstraint->scale;
	streamvec3_t = &streamPhysConstraint->scale;
	outvec3_t = &outPhysConstraint->scale;
	Save_vec3_t( false );
	varfloat = &varPhysConstraint->spin_scale;
	streamfloat = &streamPhysConstraint->spin_scale;
	outfloat = &outPhysConstraint->spin_scale;
	Save_float( false );
	varfloat = &varPhysConstraint->minAngle;
	streamfloat = &streamPhysConstraint->minAngle;
	outfloat = &outPhysConstraint->minAngle;
	Save_float( false );
	varfloat = &varPhysConstraint->maxAngle;
	streamfloat = &streamPhysConstraint->maxAngle;
	outfloat = &outPhysConstraint->maxAngle;
	Save_float( false );
	varMaterialHandle = &varPhysConstraint->material;
	streamMaterialHandle = &streamPhysConstraint->material;
	outMaterialHandle = &outPhysConstraint->material;
	Save_MaterialHandle( false );
	varint = &varPhysConstraint->constraintHandle;
	streamint = &streamPhysConstraint->constraintHandle;
	outint = &outPhysConstraint->constraintHandle;
	Save_int( false );
	varint = &varPhysConstraint->rope_index;
	streamint = &streamPhysConstraint->rope_index;
	outint = &outPhysConstraint->rope_index;
	Save_int( false );
}

void Save_PhysConstraintArray( bool atStreamStart, int count )
{
	PhysConstraint *var;
	PhysConstraint *stream;
	PhysConstraint *out;
	int i;

	Save_Stream( atStreamStart, varPhysConstraint, count * sizeof( PhysConstraint ), (void **)&outPhysConstraint );
	var = varPhysConstraint;
	stream = streamPhysConstraint;
	out = outPhysConstraint;
	for ( i = 0; i < count; ++i )
	{
		varPhysConstraint = var;
		streamPhysConstraint = stream;
		outPhysConstraint = out;
		Save_PhysConstraint( false );
		++var;
		++stream;
		++out;
	}
}

void Save_PhysConstraints( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_PHYSCONSTRAINTS, varPhysConstraints );
	Save_Stream( atStreamStart, varPhysConstraints, sizeof( PhysConstraints ), (void **)&outPhysConstraints );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = const_cast< XString * >( &varPhysConstraints->name );
	streamXString = const_cast< XString * >( &streamPhysConstraints->name );
	outXString = const_cast< XString * >( &outPhysConstraints->name );
	Save_XString( false );
	varuint = &varPhysConstraints->count;
	streamuint = &streamPhysConstraints->count;
	outuint = &outPhysConstraints->count;
	Save_uint( false );
	varPhysConstraint = varPhysConstraints->data;
	streamPhysConstraint = streamPhysConstraints->data;
	outPhysConstraint = outPhysConstraints->data;
	Save_PhysConstraintArray( false, 16 );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_PhysConstraintsPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPhysConstraintsPtr, sizeof( PhysConstraints * ), (void **)&outPhysConstraintsPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varPhysConstraintsPtr )
	{
		*outPhysConstraintsPtr = reinterpret_cast< PhysConstraints * >( DB_FindStreamData( *varPhysConstraintsPtr ) );
		assert( *outPhysConstraintsPtr != reinterpret_cast< PhysConstraints * >( 0xFFFFFFFF ) );
		if ( !*outPhysConstraintsPtr )
		{
			*outPhysConstraintsPtr = AllocSave_PhysConstraints();
			varPhysConstraints = *varPhysConstraintsPtr;
			streamPhysConstraints = *outPhysConstraintsPtr;
			DB_AddStreamData( *varPhysConstraintsPtr, DB_ConvertPointerToAlias( streamPhysConstraintsPtr, reinterpret_cast< unsigned int * >( outPhysConstraintsPtr ) ) );
			Save_PhysConstraints( true );
		}
	}
	DB_PopStreamPos();
}

void Mark_PhysConstraint( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPhysConstraint, sizeof( PhysConstraint ) );
	varScriptString = &varPhysConstraint->targetname;
	Mark_ScriptString( false );
	varScriptString = &varPhysConstraint->target_ent1;
	Mark_ScriptString( false );
	varXString = const_cast< XString * >( &varPhysConstraint->target_bone1 );
	Mark_XString( false );
	varScriptString = &varPhysConstraint->target_ent2;
	Mark_ScriptString( false );
	varXString = const_cast< XString * >( &varPhysConstraint->target_bone2 );
	Mark_XString( false );
	varMaterialHandle = &varPhysConstraint->material;
	Mark_MaterialHandle( false );
}

void Mark_PhysConstraintArray( bool atStreamStart, int count )
{
	PhysConstraint *var;
	int i;

	Mark_Stream( atStreamStart, varPhysConstraint, count * sizeof( PhysConstraint ) );
	var = varPhysConstraint;
	for ( i = 0; i < count; ++i )
	{
		varPhysConstraint = var;
		Mark_PhysConstraint( false );
		++var;
	}
}

void Mark_PhysConstraints( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPhysConstraints, sizeof( PhysConstraints ) );
	varXString = const_cast< XString * >( &varPhysConstraints->name );
	Mark_XString( false );
	varPhysConstraint = varPhysConstraints->data;
	Mark_PhysConstraintArray( false, 16 );
}

void Mark_PhysConstraintsPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPhysConstraintsPtr, sizeof( PhysConstraints * ) );
	if ( *varPhysConstraintsPtr )
	{
		if ( !DB_FindStreamData( *varPhysConstraintsPtr ) )
		{
			varPhysConstraints = *varPhysConstraintsPtr;
			DB_AddStreamData( *varPhysConstraintsPtr, 0xFFFFFFFF );
			Mark_PhysConstraints( true );
		}
	}
}

static void Save_ConstraintType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varConstraintType, sizeof( ConstraintType ), (void **)&outConstraintType );
	Save_ConstraintTypeEndian( varConstraintType, outConstraintType );
}

static void Save_AttachPointType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varAttachPointType, sizeof( AttachPointType ), (void **)&outAttachPointType );
	Save_AttachPointTypeEndian( varAttachPointType, outAttachPointType );
}

void Save_ConstraintTypeArray( bool atStreamStart, int count )
{
	ConstraintType *var;
	ConstraintType *stream;
	ConstraintType *out;
	int i;

	Save_Stream( atStreamStart, varConstraintType, count * sizeof( ConstraintType ), (void **)&outConstraintType );
	var = varConstraintType;
	stream = streamConstraintType;
	out = outConstraintType;
	for ( i = 0; i < count; ++i )
	{
		varConstraintType = var;
		streamConstraintType = stream;
		outConstraintType = out;
		Save_ConstraintType( false );
		++var;
		++stream;
		++out;
	}
}

void Save_AttachPointTypeArray( bool atStreamStart, int count )
{
	AttachPointType *var;
	AttachPointType *stream;
	AttachPointType *out;
	int i;

	Save_Stream( atStreamStart, varAttachPointType, count * sizeof( AttachPointType ), (void **)&outAttachPointType );
	var = varAttachPointType;
	stream = streamAttachPointType;
	out = outAttachPointType;
	for ( i = 0; i < count; ++i )
	{
		varAttachPointType = var;
		streamAttachPointType = stream;
		outAttachPointType = out;
		Save_AttachPointType( false );
		++var;
		++stream;
		++out;
	}
}

static ConstraintType *AllocSave_ConstraintType()
{
	return reinterpret_cast< ConstraintType * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_ConstraintType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varConstraintType, sizeof( ConstraintType ) );
}

static void Mark_ConstraintTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varConstraintType, count * sizeof( ConstraintType ) );
}

static AttachPointType *AllocSave_AttachPointType()
{
	return reinterpret_cast< AttachPointType * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_AttachPointType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varAttachPointType, sizeof( AttachPointType ) );
}

static void Mark_AttachPointTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varAttachPointType, count * sizeof( AttachPointType ) );
}

static PhysConstraint *AllocSave_PhysConstraint()
{
	return reinterpret_cast< PhysConstraint * >( DB_AllocStreamPos( 3 ) );
}

static PhysConstraints *AllocSave_PhysConstraints()
{
	return reinterpret_cast< PhysConstraints * >( DB_AllocStreamPos( 3 ) );
}

static PhysConstraints * *AllocSave_PhysConstraintsPtr()
{
	return reinterpret_cast< PhysConstraints * * >( DB_AllocStreamPos( 3 ) );
}

#endif
