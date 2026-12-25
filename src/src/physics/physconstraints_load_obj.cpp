/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <stddef.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/com_memory.h"

#include "../universal/file_system.h"
#include "physconstraints_db.h"

int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
int FS_Read( void *buffer, int len, int h );
void FS_FCloseFile( int h );

#define MAX_PHYS_CONSTRAINTS 16
#define PHYSCONSTRAINTS_MAX_FILE_BUFFER 8192

enum
{
	PCFT_CONSTRAINT_TYPE = 12,
	PCFT_NUM_FIELD_TYPES = 13
};

static const char *s_constraintTypeNames[NUM_CONSTRAINT_TYPES] =
{
	"none",
	"point",
	"distance",
	"hinge",
	"joint",
	"actuator",
	"fake_shake",
	"launch",
	"rope"
};

static cspField_t physConstraintsFields[] =
{
	{ "c1_type", offsetof( PhysConstraints, data[0].type ), PCFT_CONSTRAINT_TYPE },
	{ "c1_bone1_name", offsetof( PhysConstraints, data[0].target_bone1 ), CSPFT_STRING },
	{ "c1_bone2_name", offsetof( PhysConstraints, data[0].target_bone2 ), CSPFT_STRING },
	{ "c1_offsetX", offsetof( PhysConstraints, data[0].offset[0] ), CSPFT_FLOAT },
	{ "c1_offsetY", offsetof( PhysConstraints, data[0].offset[1] ), CSPFT_FLOAT },
	{ "c1_offsetZ", offsetof( PhysConstraints, data[0].offset[2] ), CSPFT_FLOAT },
	{ "c1_timeout", offsetof( PhysConstraints, data[0].timeout ), CSPFT_INT },
	{ "c1_min_health", offsetof( PhysConstraints, data[0].min_health ), CSPFT_INT },
	{ "c1_max_health", offsetof( PhysConstraints, data[0].max_health ), CSPFT_INT },
	{ "c1_damp", offsetof( PhysConstraints, data[0].damp ), CSPFT_FLOAT },
	{ "c1_power", offsetof( PhysConstraints, data[0].power ), CSPFT_FLOAT },
	{ "c1_spin_scale", offsetof( PhysConstraints, data[0].spin_scale ), CSPFT_FLOAT },
	{ "c1_shakescalex", offsetof( PhysConstraints, data[0].scale[0] ), CSPFT_FLOAT },
	{ "c1_shakescaley", offsetof( PhysConstraints, data[0].scale[1] ), CSPFT_FLOAT },
	{ "c1_shakescalez", offsetof( PhysConstraints, data[0].scale[2] ), CSPFT_FLOAT },
	{ "c1_min_angle", offsetof( PhysConstraints, data[0].minAngle ), CSPFT_FLOAT },
	{ "c1_max_angle", offsetof( PhysConstraints, data[0].maxAngle ), CSPFT_FLOAT },
	{ "c1_yaw", offsetof( PhysConstraints, data[0].scale[1] ), CSPFT_FLOAT },
	{ "c1_pitch", offsetof( PhysConstraints, data[0].scale[0] ), CSPFT_FLOAT },

	{ "c2_type", offsetof( PhysConstraints, data[1].type ), PCFT_CONSTRAINT_TYPE },
	{ "c2_bone1_name", offsetof( PhysConstraints, data[1].target_bone1 ), CSPFT_STRING },
	{ "c2_bone2_name", offsetof( PhysConstraints, data[1].target_bone2 ), CSPFT_STRING },
	{ "c2_offsetX", offsetof( PhysConstraints, data[1].offset[0] ), CSPFT_FLOAT },
	{ "c2_offsetY", offsetof( PhysConstraints, data[1].offset[1] ), CSPFT_FLOAT },
	{ "c2_offsetZ", offsetof( PhysConstraints, data[1].offset[2] ), CSPFT_FLOAT },
	{ "c2_timeout", offsetof( PhysConstraints, data[1].timeout ), CSPFT_INT },
	{ "c2_min_health", offsetof( PhysConstraints, data[1].min_health ), CSPFT_INT },
	{ "c2_max_health", offsetof( PhysConstraints, data[1].max_health ), CSPFT_INT },
	{ "c2_damp", offsetof( PhysConstraints, data[1].damp ), CSPFT_FLOAT },
	{ "c2_power", offsetof( PhysConstraints, data[1].power ), CSPFT_FLOAT },
	{ "c2_min_angle", offsetof( PhysConstraints, data[1].minAngle ), CSPFT_FLOAT },
	{ "c2_max_angle", offsetof( PhysConstraints, data[1].maxAngle ), CSPFT_FLOAT },

	{ "c3_type", offsetof( PhysConstraints, data[2].type ), PCFT_CONSTRAINT_TYPE },
	{ "c3_bone1_name", offsetof( PhysConstraints, data[2].target_bone1 ), CSPFT_STRING },
	{ "c3_bone2_name", offsetof( PhysConstraints, data[2].target_bone2 ), CSPFT_STRING },
	{ "c3_offsetX", offsetof( PhysConstraints, data[2].offset[0] ), CSPFT_FLOAT },
	{ "c3_offsetY", offsetof( PhysConstraints, data[2].offset[1] ), CSPFT_FLOAT },
	{ "c3_offsetZ", offsetof( PhysConstraints, data[2].offset[2] ), CSPFT_FLOAT },
	{ "c3_timeout", offsetof( PhysConstraints, data[2].timeout ), CSPFT_INT },
	{ "c3_min_health", offsetof( PhysConstraints, data[2].min_health ), CSPFT_INT },
	{ "c3_max_health", offsetof( PhysConstraints, data[2].max_health ), CSPFT_INT },
	{ "c3_damp", offsetof( PhysConstraints, data[2].damp ), CSPFT_FLOAT },
	{ "c3_power", offsetof( PhysConstraints, data[2].power ), CSPFT_FLOAT },
	{ "c3_min_angle", offsetof( PhysConstraints, data[2].minAngle ), CSPFT_FLOAT },
	{ "c3_max_angle", offsetof( PhysConstraints, data[2].maxAngle ), CSPFT_FLOAT },

	{ "c4_type", offsetof( PhysConstraints, data[3].type ), PCFT_CONSTRAINT_TYPE },
	{ "c4_bone1_name", offsetof( PhysConstraints, data[3].target_bone1 ), CSPFT_STRING },
	{ "c4_bone2_name", offsetof( PhysConstraints, data[3].target_bone2 ), CSPFT_STRING },
	{ "c4_offsetX", offsetof( PhysConstraints, data[3].offset[0] ), CSPFT_FLOAT },
	{ "c4_offsetY", offsetof( PhysConstraints, data[3].offset[1] ), CSPFT_FLOAT },
	{ "c4_offsetZ", offsetof( PhysConstraints, data[3].offset[2] ), CSPFT_FLOAT },
	{ "c4_timeout", offsetof( PhysConstraints, data[3].timeout ), CSPFT_INT },
	{ "c4_min_health", offsetof( PhysConstraints, data[3].min_health ), CSPFT_INT },
	{ "c4_max_health", offsetof( PhysConstraints, data[3].max_health ), CSPFT_INT },
	{ "c4_damp", offsetof( PhysConstraints, data[3].damp ), CSPFT_FLOAT },
	{ "c4_power", offsetof( PhysConstraints, data[3].power ), CSPFT_FLOAT },
	{ "c4_min_angle", offsetof( PhysConstraints, data[3].minAngle ), CSPFT_FLOAT },
	{ "c4_max_angle", offsetof( PhysConstraints, data[3].maxAngle ), CSPFT_FLOAT }
};

/*
=============
PhysConstraints_Strcpy
=============
*/
static void PhysConstraints_Strcpy( unsigned char *member, const char *keyValue )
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
PhysConstraints_ParseSpecificField
=============
*/
static int PhysConstraints_ParseSpecificField( unsigned char *pStruct, const char *pValue, const int fieldType, const int fieldOffset )
{
	PhysConstraints *constraints = (PhysConstraints *)pStruct;
	PhysConstraint *c = &constraints->data[constraints->count];

	if ( fieldType != PCFT_CONSTRAINT_TYPE )
	{
		Com_Error( ERR_DROP, "Bad constraint field type %i\n", fieldType );
		return 0;
	}

	int i;
	for ( i = 0; i < NUM_CONSTRAINT_TYPES; ++i )
	{
		if ( !I_stricmp( pValue, s_constraintTypeNames[i] ) )
		{
			if ( i != CONSTRAINT_NONE )
			{
				c->type = (ConstraintType)i;
				if ( constraints->count >= MAX_PHYS_CONSTRAINTS )
					Com_Error( ERR_DROP, "Cosntraints array overflow\n" );
				++constraints->count;
			}
			break;
		}
	}

	if ( i == NUM_CONSTRAINT_TYPES )
		Com_Error( ERR_DROP, "Unknown constraint type [s]\n", pValue );

	return 1;
}

/*
=============
PhysConstraintsLoadFile
=============
*/
PhysConstraints *PhysConstraintsLoadFile( const char *name, void *(*Alloc)( int ) )
{
	char path[MAX_QPATH];
	char buffer[PHYSCONSTRAINTS_MAX_FILE_BUFFER];
	int file;
	const char *magic = "PHYSCONSTRAINTS";
	int magicLength = (int)strlen( magic );

	if ( !strlen( name ) )
		return NULL;
	if ( Com_sprintf( path, sizeof( path ), "physconstraints/%s", name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: filename '%s' too long\n", path );
		return NULL;
	}

	int fileLength = FS_FOpenFileByMode( path, &file, FS_READ );
	if ( fileLength < 0 )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: physics constraints '%s' not found\n", name );
		return NULL;
	}
	FS_Read( buffer, magicLength, file );
	buffer[magicLength] = '\0';
	if ( strncmp( buffer, magic, magicLength ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: file [%s] is not a physics constraints file\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	if ( fileLength - magicLength >= (int)sizeof( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: physics constraints file [%s] is to big\n", name );
		FS_FCloseFile( file );
		return NULL;
	}
	FS_Read( buffer, fileLength - magicLength, file );
	buffer[fileLength - magicLength] = '\0';
	FS_FCloseFile( file );
	if ( !Info_Validate( buffer ) )
	{
		Com_PrintError( CON_CHANNEL_PHYS, "ERROR: physics constraints file [%s] is not valid\n", name );
		return NULL;
	}

	PhysConstraints *constraints = (PhysConstraints *)Alloc( sizeof( PhysConstraints ) );
	memset( constraints, 0, sizeof( PhysConstraints ) );
	for ( int i = 0; i < MAX_PHYS_CONSTRAINTS; ++i )
	{
		constraints->data[i].target_bone1 = "";
		constraints->data[i].attach_point_type1 = ATTACH_POINT_BONE;
		constraints->data[i].target_bone2 = "";
		constraints->data[i].attach_point_type2 = ATTACH_POINT_BONE;
	}

	if ( !ParseConfigStringToStruct( (unsigned char *)constraints, physConstraintsFields, ARRAY_COUNT( physConstraintsFields ), buffer, PCFT_NUM_FIELD_TYPES, PhysConstraints_ParseSpecificField, PhysConstraints_Strcpy ) )
		return NULL;

	int count = (int)constraints->count;
	for ( int i = 0; i < count; ++i )
	{
		if ( constraints->data[i].type == CONSTRAINT_ACTUATOR )
		{
			if ( constraints->count >= MAX_PHYS_CONSTRAINTS )
				Com_Error( ERR_DROP, "Cosntraints array overflow\n" );
			PhysConstraint *dst = &constraints->data[constraints->count++];
			memcpy( dst, &constraints->data[i], sizeof( PhysConstraint ) );
			dst->type = CONSTRAINT_POINT;
		}
		else if ( constraints->data[i].type == CONSTRAINT_LAUNCH )
		{
			constraints->data[i].scale[2] = 0.0f;
		}
	}

	return constraints;
}
