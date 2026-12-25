/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/com_memory.h"
#include "../script/scr_stringlist.h"

#include "../universal/file_system.h"
#include "../xanim/xmodel.h"
#include "destructibledef.h"

int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
int FS_Read( void *buffer, int len, int h );
void FS_FCloseFile( int h );

PhysConstraints *PhysConstraintsPrecache( const char *name, void *(*alloc)( int ) );
snd_alias_list_t *Com_FindSoundAlias( const char *name );
FxEffectDef *FX_Register( const char *name );

enum
{
	CSPFT_FX = 8,
	CSPFT_XMODEL = 9,
	CSPFT_SOUND = 11,

	DPFT_EXPLOSIVE_ONLY_0 = 12,
	DPFT_EXPLOSIVE_ONLY_1 = 13,
	DPFT_EXPLOSIVE_ONLY_2 = 14,
	DPFT_EXPLOSIVE_ONLY_3 = 15,
	DPFT_EXPLOSIVE_ONLY_4 = 16,
	DPFT_NUM_FIELD_TYPES = 17
};

enum
{
	DDFT_PIECE_FIRST = 12,
	DDFT_PIECE_LAST = 43,
	DDFT_HEALTH_FIRST = 44,
	DDFT_HEALTH_LAST = 75,
	DDFT_ATTACH_BONE_FIRST = 76,
	DDFT_ATTACH_BONE_LAST = 107,
	DDFT_PARENT_PIECE_FIRST = 108,
	DDFT_PARENT_PIECE_LAST = 139,
	DDFT_PARENT_DAMAGE_FIRST = 140,
	DDFT_PARENT_DAMAGE_LAST = 171,
	DDFT_BULLET_DAMAGE_SCALE_FIRST = 172,
	DDFT_BULLET_DAMAGE_SCALE_LAST = 203,
	DDFT_EXPLOSIVE_DAMAGE_SCALE_FIRST = 204,
	DDFT_EXPLOSIVE_DAMAGE_SCALE_LAST = 235,
	DDFT_PHYS_CONSTRAINT_FIRST = 236,
	DDFT_PHYS_CONSTRAINT_LAST = 267,
	DDFT_DAMAGE_SOUND_FIRST = 268,
	DDFT_DAMAGE_SOUND_LAST = 299,
	DDFT_BURN_EFFECT_FIRST = 300,
	DDFT_BURN_EFFECT_LAST = 331,
	DDFT_BURN_SOUND_FIRST = 332,
	DDFT_BURN_SOUND_LAST = 363,
	DDFT_DAMAGE_ENTITY_FIRST = 364,
	DDFT_DAMAGE_ENTITY_LAST = 395,
	DDFT_PIECE_LABEL_FIRST = 396,
	DDFT_PIECE_LABEL_LAST = 427,
	DDFT_NUM_FIELD_TYPES = 428
};

#define DD_PIECE_FLAG_EXPLOSIVE_ONLY 1
#define DD_PIECE_PATH_SIZE 128
#define DD_PIECE_FILE_BUFFER_SIZE 8192
#define DD_DEF_FILE_BUFFER_SIZE 16384

static cspField_t destructiblePieceFields[] =
{
	{ "model", offsetof( DestructiblePiece, stages[0].model ), CSPFT_XMODEL },
	{ "breakHealth", offsetof( DestructiblePiece, stages[0].breakHealth ), CSPFT_FLOAT },
	{ "explosiveDamageOnly", offsetof( DestructiblePiece, stages[0].flags ), DPFT_EXPLOSIVE_ONLY_0 },
	{ "breakEffect", offsetof( DestructiblePiece, stages[0].breakEffect ), CSPFT_FX },
	{ "breakSound", offsetof( DestructiblePiece, stages[0].breakSound ), CSPFT_SOUND },
	{ "loopSound", offsetof( DestructiblePiece, stages[0].loopSound ), CSPFT_STRING },
	{ "breakNotify", offsetof( DestructiblePiece, stages[0].breakNotify ), CSPFT_STRING },
	{ "spawnModel1", offsetof( DestructiblePiece, stages[0].spawnModel[0] ), CSPFT_XMODEL },
	{ "spawnModel2", offsetof( DestructiblePiece, stages[0].spawnModel[1] ), CSPFT_XMODEL },

	{ "modelD1", offsetof( DestructiblePiece, stages[1].model ), CSPFT_XMODEL },
	{ "breakHealthD1", offsetof( DestructiblePiece, stages[1].breakHealth ), CSPFT_FLOAT },
	{ "explosiveDamageOnlyD1", offsetof( DestructiblePiece, stages[1].flags ), DPFT_EXPLOSIVE_ONLY_1 },
	{ "breakEffectD1", offsetof( DestructiblePiece, stages[1].breakEffect ), CSPFT_FX },
	{ "breakSoundD1", offsetof( DestructiblePiece, stages[1].breakSound ), CSPFT_SOUND },
	{ "loopSoundD1", offsetof( DestructiblePiece, stages[1].loopSound ), CSPFT_STRING },
	{ "breakNotifyD1", offsetof( DestructiblePiece, stages[1].breakNotify ), CSPFT_STRING },
	{ "spawnModel1D1", offsetof( DestructiblePiece, stages[1].spawnModel[0] ), CSPFT_XMODEL },
	{ "spawnModel2D1", offsetof( DestructiblePiece, stages[1].spawnModel[1] ), CSPFT_XMODEL },

	{ "modelD2", offsetof( DestructiblePiece, stages[2].model ), CSPFT_XMODEL },
	{ "breakHealthD2", offsetof( DestructiblePiece, stages[2].breakHealth ), CSPFT_FLOAT },
	{ "explosiveDamageOnlyD2", offsetof( DestructiblePiece, stages[2].flags ), DPFT_EXPLOSIVE_ONLY_2 },
	{ "breakEffectD2", offsetof( DestructiblePiece, stages[2].breakEffect ), CSPFT_FX },
	{ "breakSoundD2", offsetof( DestructiblePiece, stages[2].breakSound ), CSPFT_SOUND },
	{ "loopSoundD2", offsetof( DestructiblePiece, stages[2].loopSound ), CSPFT_STRING },
	{ "breakNotifyD2", offsetof( DestructiblePiece, stages[2].breakNotify ), CSPFT_STRING },
	{ "spawnModel1D2", offsetof( DestructiblePiece, stages[2].spawnModel[0] ), CSPFT_XMODEL },
	{ "spawnModel2D2", offsetof( DestructiblePiece, stages[2].spawnModel[1] ), CSPFT_XMODEL },

	{ "modelD3", offsetof( DestructiblePiece, stages[3].model ), CSPFT_XMODEL },
	{ "breakHealthD3", offsetof( DestructiblePiece, stages[3].breakHealth ), CSPFT_FLOAT },
	{ "explosiveDamageOnlyD3", offsetof( DestructiblePiece, stages[3].flags ), DPFT_EXPLOSIVE_ONLY_3 },
	{ "breakEffectD3", offsetof( DestructiblePiece, stages[3].breakEffect ), CSPFT_FX },
	{ "breakSoundD3", offsetof( DestructiblePiece, stages[3].breakSound ), CSPFT_SOUND },
	{ "loopSoundD3", offsetof( DestructiblePiece, stages[3].loopSound ), CSPFT_STRING },
	{ "breakNotifyD3", offsetof( DestructiblePiece, stages[3].breakNotify ), CSPFT_STRING },
	{ "spawnModel1D3", offsetof( DestructiblePiece, stages[3].spawnModel[0] ), CSPFT_XMODEL },
	{ "spawnModel2D3", offsetof( DestructiblePiece, stages[3].spawnModel[1] ), CSPFT_XMODEL },

	{ "modelD4", offsetof( DestructiblePiece, stages[4].model ), CSPFT_XMODEL },
	{ "breakHealthD4", offsetof( DestructiblePiece, stages[4].breakHealth ), CSPFT_FLOAT },
	{ "explosiveDamageOnlyD4", offsetof( DestructiblePiece, stages[4].flags ), DPFT_EXPLOSIVE_ONLY_4 },
	{ "breakEffectD4", offsetof( DestructiblePiece, stages[4].breakEffect ), CSPFT_FX },
	{ "breakSoundD4", offsetof( DestructiblePiece, stages[4].breakSound ), CSPFT_SOUND },
	{ "loopSoundD4", offsetof( DestructiblePiece, stages[4].loopSound ), CSPFT_STRING },
	{ "breakNotifyD4", offsetof( DestructiblePiece, stages[4].breakNotify ), CSPFT_STRING },
	{ "spawnModel1D4", offsetof( DestructiblePiece, stages[4].spawnModel[0] ), CSPFT_XMODEL },
	{ "spawnModel2D4", offsetof( DestructiblePiece, stages[4].spawnModel[1] ), CSPFT_XMODEL }
};

#define DD_PIECE_TRIPLE( n ) \
	{ "piece" #n, 0, DDFT_PIECE_FIRST + n }, \
	{ "piece" #n "Health", 0, DDFT_HEALTH_FIRST + n }, \
	{ "piece" #n "AttachBone", 0, DDFT_ATTACH_BONE_FIRST + n }

#define DD_FIELD_32( prefix, base ) \
	{ prefix "0", 0, base + 0 }, { prefix "1", 0, base + 1 }, { prefix "2", 0, base + 2 }, { prefix "3", 0, base + 3 }, \
	{ prefix "4", 0, base + 4 }, { prefix "5", 0, base + 5 }, { prefix "6", 0, base + 6 }, { prefix "7", 0, base + 7 }, \
	{ prefix "8", 0, base + 8 }, { prefix "9", 0, base + 9 }, { prefix "10", 0, base + 10 }, { prefix "11", 0, base + 11 }, \
	{ prefix "12", 0, base + 12 }, { prefix "13", 0, base + 13 }, { prefix "14", 0, base + 14 }, { prefix "15", 0, base + 15 }, \
	{ prefix "16", 0, base + 16 }, { prefix "17", 0, base + 17 }, { prefix "18", 0, base + 18 }, { prefix "19", 0, base + 19 }, \
	{ prefix "20", 0, base + 20 }, { prefix "21", 0, base + 21 }, { prefix "22", 0, base + 22 }, { prefix "23", 0, base + 23 }, \
	{ prefix "24", 0, base + 24 }, { prefix "25", 0, base + 25 }, { prefix "26", 0, base + 26 }, { prefix "27", 0, base + 27 }, \
	{ prefix "28", 0, base + 28 }, { prefix "29", 0, base + 29 }, { prefix "30", 0, base + 30 }, { prefix "31", 0, base + 31 }

static cspField_t destructibleDefFields[] =
{
	{ "clientOnly", offsetof( DestructibleDef, clientOnly ), CSPFT_QBOOLEAN },
	{ "pristineModel", offsetof( DestructibleDef, model ), CSPFT_XMODEL },
	DD_PIECE_TRIPLE( 0 ),
	DD_PIECE_TRIPLE( 1 ),
	DD_PIECE_TRIPLE( 2 ),
	DD_PIECE_TRIPLE( 3 ),
	DD_PIECE_TRIPLE( 3 ),
	DD_PIECE_TRIPLE( 4 ),
	DD_PIECE_TRIPLE( 5 ),
	DD_PIECE_TRIPLE( 6 ),
	DD_PIECE_TRIPLE( 7 ),
	DD_PIECE_TRIPLE( 8 ),
	DD_PIECE_TRIPLE( 9 ),
	DD_PIECE_TRIPLE( 10 ),
	DD_PIECE_TRIPLE( 11 ),
	DD_PIECE_TRIPLE( 12 ),
	DD_PIECE_TRIPLE( 13 ),
	DD_PIECE_TRIPLE( 14 ),
	DD_PIECE_TRIPLE( 15 ),
	DD_PIECE_TRIPLE( 16 ),
	DD_PIECE_TRIPLE( 17 ),
	DD_PIECE_TRIPLE( 18 ),
	DD_PIECE_TRIPLE( 19 ),
	DD_PIECE_TRIPLE( 20 ),
	DD_PIECE_TRIPLE( 21 ),
	DD_PIECE_TRIPLE( 22 ),
	DD_PIECE_TRIPLE( 23 ),
	DD_PIECE_TRIPLE( 24 ),
	DD_PIECE_TRIPLE( 25 ),
	DD_PIECE_TRIPLE( 26 ),
	DD_PIECE_TRIPLE( 27 ),
	DD_PIECE_TRIPLE( 28 ),
	DD_PIECE_TRIPLE( 29 ),
	DD_PIECE_TRIPLE( 30 ),
	DD_PIECE_TRIPLE( 31 ),
	DD_FIELD_32( "parentPiece", DDFT_PARENT_PIECE_FIRST ),
	DD_FIELD_32( "parentDamage", DDFT_PARENT_DAMAGE_FIRST ),
	DD_FIELD_32( "bulletDamageScale", DDFT_BULLET_DAMAGE_SCALE_FIRST ),
	DD_FIELD_32( "explosiveDamageScale", DDFT_EXPLOSIVE_DAMAGE_SCALE_FIRST ),
	DD_FIELD_32( "physConstraint", DDFT_PHYS_CONSTRAINT_FIRST ),
	DD_FIELD_32( "damageSound", DDFT_DAMAGE_SOUND_FIRST ),
	DD_FIELD_32( "burnEffect", DDFT_BURN_EFFECT_FIRST ),
	DD_FIELD_32( "burnSound", DDFT_BURN_SOUND_FIRST ),
	DD_FIELD_32( "damageEntity", DDFT_DAMAGE_ENTITY_FIRST ),
	DD_FIELD_32( "pieceLabel", DDFT_PIECE_LABEL_FIRST )
};

/*
=============
Destructible_Strcpy
=============
*/
static void Destructible_Strcpy( unsigned char *member, const char *keyValue )
{
	if ( !*keyValue )
	{
		*(const char **)member = "";
		return;
	}

	char *buffer = (char *)Hunk_AllocLowAlignInternal( strlen( keyValue ) + 1, 1 );
	strcpy( buffer, keyValue );
	*(const char **)member = buffer;
}

/*
=============
DestructiblePiece_ParseSpecificField
=============
*/
static int DestructiblePiece_ParseSpecificField( unsigned char *pStruct, const char *pValue, const int fieldType, const int fieldOffset )
{
	DestructiblePiece *piece = (DestructiblePiece *)pStruct;

	if ( fieldType >= DPFT_EXPLOSIVE_ONLY_0 && fieldType <= DPFT_EXPLOSIVE_ONLY_4 )
	{
		unsigned int stage = fieldType - DPFT_EXPLOSIVE_ONLY_0;
		if ( atoi( pValue ) )
			piece->stages[stage].flags |= DD_PIECE_FLAG_EXPLOSIVE_ONLY;
		return 1;
	}

	return 0;
}

/*
=============
DestructiblePiecesLoadFile
=============
*/
DestructiblePiece *DestructiblePiecesLoadFile( const char *name, DestructiblePiece *piece )
{
	char path[DD_PIECE_PATH_SIZE];
	char buffer[DD_PIECE_FILE_BUFFER_SIZE];
	int file;
	const char *magic = "DESTRUCTIBLEPIECE";
	int magicLength = (int)strlen( magic );

	if ( !strlen( name ) )
		return NULL;
	if ( Com_sprintf( path, sizeof( path ), "destructiblepiece/%s", name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: filename '%s' too long\n", path );
		return NULL;
	}

	int fileLength = FS_FOpenFileByMode( path, &file, FS_READ );
	if ( fileLength < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: destructible piece '%s' not found\n", name );
		return NULL;
	}
	FS_Read( buffer, magicLength, file );
	buffer[magicLength] = '\0';
	if ( strncmp( buffer, magic, magicLength ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: file [%s] is not a destructible piece file\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	if ( fileLength - magicLength >= (int)sizeof( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: destructible piece file [%s] is to big\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	FS_Read( buffer, fileLength - magicLength, file );
	buffer[fileLength - magicLength] = '\0';
	FS_FCloseFile( file );
	if ( !Info_Validate( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: destructible piece file [%s] is not valid\n", name );
		return NULL;
	}

	memset( piece, 0, sizeof( DestructiblePiece ) );
	if ( !ParseConfigStringToStruct( (unsigned char *)piece, destructiblePieceFields, ARRAY_COUNT( destructiblePieceFields ), buffer, DPFT_NUM_FIELD_TYPES, DestructiblePiece_ParseSpecificField, Destructible_Strcpy ) )
		return NULL;

	return piece;
}

/*
=============
DestructibleDef_ParseSpecificField
=============
*/
static int DestructibleDef_ParseSpecificField( unsigned char *pStruct, const char *pValue, const int fieldType, const int fieldOffset )
{
	DestructibleDef *def = (DestructibleDef *)pStruct;

	if ( !def->pieces )
	{
		if ( fieldType >= DDFT_PIECE_FIRST && fieldType <= DDFT_PIECE_LAST )
		{
			int count = fieldType - DDFT_PIECE_FIRST + 1;
			if ( count > def->numPieces )
				def->numPieces = count;
		}
		return 1;
	}

	if ( fieldType >= DDFT_PIECE_FIRST && fieldType <= DDFT_PIECE_LAST )
	{
		int index = fieldType - DDFT_PIECE_FIRST;
		DestructiblePiecesLoadFile( pValue, &def->pieces[index] );
	}
	else if ( fieldType >= DDFT_HEALTH_FIRST && fieldType <= DDFT_HEALTH_LAST )
	{
		int index = fieldType - DDFT_HEALTH_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].health = atoi( pValue );
	}
	else if ( fieldType >= DDFT_ATTACH_BONE_FIRST && fieldType <= DDFT_ATTACH_BONE_LAST )
	{
		int index = fieldType - DDFT_ATTACH_BONE_FIRST;
		if ( index < def->numPieces )
		{
			Destructible_Strcpy( (unsigned char *)&def->pieces[index].attachBoneName, pValue );
			def->pieces[index].attachBone = (unsigned short)SL_FindLowercaseString( pValue );
			if ( !def->pieces[index].attachBone )
				Com_PrintError( CON_CHANNEL_DONT_FILTER, "ERROR: attach bone '%s' not found for destructiblePiece w/ model '%s'\n", pValue, def->pieces[index].stages[0].model->name );
		}
	}
	else if ( fieldType >= DDFT_PARENT_PIECE_FIRST && fieldType <= DDFT_PARENT_PIECE_LAST )
	{
		int index = fieldType - DDFT_PARENT_PIECE_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].parentPiece = (unsigned char)atoi( pValue );
	}
	else if ( fieldType >= DDFT_PARENT_DAMAGE_FIRST && fieldType <= DDFT_PARENT_DAMAGE_LAST )
	{
		int index = fieldType - DDFT_PARENT_DAMAGE_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].parentDamage = (float)(atoi( pValue ) / 100.0);
	}
	else if ( fieldType >= DDFT_BULLET_DAMAGE_SCALE_FIRST && fieldType <= DDFT_BULLET_DAMAGE_SCALE_LAST )
	{
		int index = fieldType - DDFT_BULLET_DAMAGE_SCALE_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].bulletDamageScale = (float)atof( pValue );
	}
	else if ( fieldType >= DDFT_EXPLOSIVE_DAMAGE_SCALE_FIRST && fieldType <= DDFT_EXPLOSIVE_DAMAGE_SCALE_LAST )
	{
		int index = fieldType - DDFT_EXPLOSIVE_DAMAGE_SCALE_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].explosiveDamageScale = (float)atof( pValue );
	}
	else if ( fieldType >= DDFT_PHYS_CONSTRAINT_FIRST && fieldType <= DDFT_PHYS_CONSTRAINT_LAST )
	{
		int index = fieldType - DDFT_PHYS_CONSTRAINT_FIRST;
		if ( index < def->numPieces )
		{
			if ( pValue && *pValue )
				def->pieces[index].physConstraint = PhysConstraintsPrecache( pValue, NULL );
		}
	}
	else if ( fieldType >= DDFT_DAMAGE_SOUND_FIRST && fieldType <= DDFT_DAMAGE_SOUND_LAST )
	{
		int index = fieldType - DDFT_DAMAGE_SOUND_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].damageSound = Com_FindSoundAlias( pValue );
	}
	else if ( fieldType >= DDFT_BURN_EFFECT_FIRST && fieldType <= DDFT_BURN_EFFECT_LAST )
	{
		int index = fieldType - DDFT_BURN_EFFECT_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].burnEffect = FX_Register( pValue );
	}
	else if ( fieldType >= DDFT_BURN_SOUND_FIRST && fieldType <= DDFT_BURN_SOUND_LAST )
	{
		int index = fieldType - DDFT_BURN_SOUND_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].burnSound = Com_FindSoundAlias( pValue );
	}
	else if ( fieldType >= DDFT_DAMAGE_ENTITY_FIRST && fieldType <= DDFT_DAMAGE_ENTITY_LAST )
	{
		int index = fieldType - DDFT_DAMAGE_ENTITY_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].damageEntity = (float)(atoi( pValue ) * 0.01f);
	}
	else if ( fieldType >= DDFT_PIECE_LABEL_FIRST && fieldType <= DDFT_PIECE_LABEL_LAST )
	{
		int index = fieldType - DDFT_PIECE_LABEL_FIRST;
		if ( index < def->numPieces )
			def->pieces[index].pieceLabel = (unsigned short)SL_GetLowercaseString( pValue, 0 );
	}

	return 1;
}

/*
=============
DestructibleDef_CountFieldsByType
=============
*/
// Dead-code reconstruction (not original source)
int DestructibleDef_CountFieldsByType( int fieldType, bool searchPieces )
{
	int i;
	int matches;

	matches = 0;
	if ( searchPieces )
	{
		for ( i = 0; i < (int)(sizeof( destructiblePieceFields ) / sizeof( destructiblePieceFields[0] )); i++ )
		{
			if ( destructiblePieceFields[i].iFieldType == fieldType )
				matches++;
		}
	}
	else
	{
		for ( i = 0; i < (int)(sizeof( destructibleDefFields ) / sizeof( destructibleDefFields[0] )); i++ )
		{
			if ( destructibleDefFields[i].iFieldType == fieldType )
				matches++;
		}
	}
	return matches;
}

/*
=============
DestructibleDefLoadFile
=============
*/
DestructibleDef *DestructibleDefLoadFile( const char *name, void *(*Alloc)( int ) )
{
	char path[MAX_QPATH];
	char buffer[DD_DEF_FILE_BUFFER_SIZE];
	int file;
	const char *magic = "DESTRUCTIBLEDEF";
	int magicLength = (int)strlen( magic );

	if ( !strlen( name ) )
		return NULL;
	if ( Com_sprintf( path, sizeof( path ), "destructibledef/%s", name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: filename '%s' too long\n", path );
		return NULL;
	}

	int fileLength = FS_FOpenFileByMode( path, &file, FS_READ );
	if ( fileLength < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: destructible '%s' not found\n", name );
		return NULL;
	}
	FS_Read( buffer, magicLength, file );
	buffer[magicLength] = '\0';
	if ( strncmp( buffer, magic, magicLength ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: file [%s] is not a destructible file\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	if ( fileLength - magicLength >= (int)sizeof( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: destructible file [%s] is too big\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	FS_Read( buffer, fileLength - magicLength, file );
	buffer[fileLength - magicLength] = '\0';
	FS_FCloseFile( file );
	if ( !Info_Validate( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: destructible file [%s] is not valid\n", name );
		return NULL;
	}

	DestructibleDef *def = (DestructibleDef *)Alloc( sizeof( DestructibleDef ) );
	memset( def, 0, sizeof( DestructibleDef ) );
	if ( !ParseConfigStringToStruct( (unsigned char *)def, destructibleDefFields, ARRAY_COUNT( destructibleDefFields ), buffer, DDFT_NUM_FIELD_TYPES, DestructibleDef_ParseSpecificField, Destructible_Strcpy ) )
		return NULL;

	int size = sizeof( DestructiblePiece ) * def->numPieces;
	def->pieces = (DestructiblePiece *)Alloc( size );
	memset( def->pieces, 0, size );
	if ( !ParseConfigStringToStruct( (unsigned char *)def, destructibleDefFields, ARRAY_COUNT( destructibleDefFields ), buffer, DDFT_NUM_FIELD_TYPES, DestructibleDef_ParseSpecificField, Destructible_Strcpy ) )
		return NULL;

	if ( !def->pieces[0].stages[0].model )
		return NULL;

	for ( int i = 0; i < def->numPieces; ++i )
	{
		for ( int j = 0; j < MAX_DESTRUCTIBLE_STAGES; ++j )
			def->pieces[i].stages[j].breakHealth = (float)(def->pieces[i].stages[j].breakHealth / 100.0);
	}

	return def;
}
