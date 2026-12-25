/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../script/scr_stringlist.h"
#include "../qcommon/cm_local.h"
#include "../xanim/xmodel.h"

struct FxEffectDef;
struct XModelPieces;
struct Material;

#include "../physics/physpreset.h"
#include "DynEntity_types.h"
#include "../physics/physconstraints_db.h"

struct DynEntityProps
{
	const char *name;
	bool clientOnly;
	bool clipMove;
	bool usePhysics;
	bool destroyable;
};

enum
{
	DYNENT_MAX_COUNT = 4096,
	DYNENT_LEGACY_XMODEL_PREFIX_LEN = 7,
	DYNENT_EXTRA_RUNTIME_MODELS = 256,
	DYNENT_INVALID_CONSTRAINT = 255,
};

struct DynEntityCreateParams
{
	char typeName[MAX_QPATH];
	char xModelName[MAX_QPATH];
	char physModelName[MAX_QPATH];
	char destroyFxFile[MAX_QPATH];
	char destroyPiecesFile[MAX_QPATH];
	char physPresetFile[MAX_QPATH];
	char targetname[64];
	float origin[3];
	float angles[3];
	int health;
	float centerOfMass[3];
	bool startInPhysics;
	bool autoActivate;
	bool noBulletDamage;
	bool noExplosiveDamage;
	bool autoGenPhysPreset;
	bool alwaysFloats;
};

struct ConstraintCreateParams
{
	char classname[64];
	char targetname[64];
	char target[64];
	char target2[64];
	float origin[3];
	float unused[3];
	float angles[3];
	int health;
	float min_angle;
	float max_angle;
	float damp;
	float length;
	float length_scale;
	float force_scale;
	float width;
	int spawnflags;
	char material[64];
};

struct TargetEntityInfo
{
	char classname[64];
	char targetname[64];
	unsigned short targetnameStr;
	char target[64];
	char target2[64];
	float origin[3];
	float angles[3];
	int pad;
};

__declspec(align(16)) struct PhysVec4
{
	float v[4];
};

struct PhysMat4
{
	PhysVec4 x;
	PhysVec4 y;
	PhysVec4 z;
	PhysVec4 w;

	PhysMat4( const PhysVec4 &a, const PhysVec4 &b, const PhysVec4 &c, const PhysVec4 &d )
	{
		x = a;
		y = b;
		z = c;
		w = d;
	}
};

const char *Com_EntityString( int *numEntityChars );
void Com_StripExtension( const char *in, char *out );
int Com_IsLegacyXModelName( const char *name );
void AnglesToAxis( const float angles[3], float axis[3][3] );
void AnglesToQuat( const float angles[3], float quat[4] );
void MatrixTransformVector43( const float in1[3], const float in2[4][3], float out[3] );
void MatrixTransposeTransformVector43( const float in1[3], const float in2[4][3], float out[3] );
XModel *R_RegisterModel( const char *name );
int XModelGetContents( const XModel *model );
XModelPieces *XModelPiecesRegister( const char *name );
FxEffectDef *FX_Register( const char *name );
PhysPreset *PhysPresetRegister( const char *name );
Material *Material_RegisterHandle( const char *name, int imageTrack );

// Dead-code reconstruction (not original source)
extern const float PHYS_PI = 3.1415927f;

static const DynEntityProps dynEntProps[DYNENT_TYPE_COUNT] =
{
	{ "invalid", false, false, false, false },
	{ "clutter", false, false, true, false },
	{ "destruct", false, false, true, true }
};

static const char *dynEntClassnames[2] =
{
	"dyn_brushmodel",
	"dyn_model"
};

static const char *dynConstraintClassnames[3] =
{
	"dyn_pointconstraint",
	"dyn_hingeconstraint",
	"rope"
};

static PhysVec4 PHYS_X_VEC = { { 1.0f, 0.0f, 0.0f, 0.0f } };
static PhysVec4 PHYS_Y_VEC = { { 0.0f, 1.0f, 0.0f, 0.0f } };
static PhysVec4 PHYS_Z_VEC = { { 0.0f, 0.0f, 1.0f, 0.0f } };
static PhysVec4 PHYS_PI_CONST = { { 6.2831854820251465f, 1.5707963705062866f, 0.0f, 0.0f } };
static PhysVec4 PHYS_UP_VEC = { { 0.0f, 0.0f, 1.0f, 0.0f } };
__declspec(align(16)) unsigned int g_swizzleXAZC__uint4[4] = { 0x00010203, 0x10111213, 0x08090a0b, 0x18191a1b };
__declspec(align(16)) unsigned int g_swizzleYBWD__uint4[4] = { 0x04050607, 0x14151617, 0x0c0d0e0f, 0x1c1d1e1f };
__declspec(align(16)) unsigned int g_keepXZ__uint4[4] = { 0xffffffff, 0x00000000, 0xffffffff, 0x00000000 };
__declspec(align(16)) unsigned int g_keepY__uint4[4] = { 0x00000000, 0xffffffff, 0x00000000, 0x00000000 };

static TargetEntityInfo s_dynEntInfos[8192] = { 0 };
static int s_dynEntInfoCount = 0;
static int s_infoNullCount = 0;
static TargetEntityInfo s_ropeInfos[8192] = { 0 };
static TargetEntityInfo s_scriptEntInfos[8192] = { 0 };
static int s_ropeInfoCount = 0;
static int s_scriptEntInfoCount = 0;
static TargetEntityInfo s_infoNulls[8192] = { 0 };
static PhysVec4 PHYS_ZERO_VEC = { 0 };
static PhysMat4 PHYS_IDENTITY_MATRIX( PHYS_X_VEC, PHYS_Y_VEC, PHYS_Z_VEC, PHYS_ZERO_VEC );


static char *DynEnt_CopyString( const char *str )
{
	char *buf = (char *)Hunk_AllocLowAlignInternal( strlen( str ) + 1, 1 );
	strcpy( buf, str );
	return buf;
}

static bool DynEnt_IsDynEntClassname( const char *classname )
{
	for ( unsigned int i = 0; i < 2; ++i )
	{
		if ( !I_stricmp( classname, dynEntClassnames[i] ) )
			return true;
	}
	return false;
}

static bool DynEnt_IsConstraintClassname( const char *classname )
{
	for ( unsigned int i = 0; i < 3; ++i )
	{
		if ( !I_stricmp( classname, dynConstraintClassnames[i] ) )
			return true;
	}
	return false;
}

static DynEntityType DynEnt_GetType( const char *typeName )
{
	for ( int type = 0; type < DYNENT_TYPE_COUNT; ++type )
	{
		if ( !I_stricmp( typeName, dynEntProps[type].name ) )
			return (DynEntityType)type;
	}
	return DYNENT_TYPE_INVALID;
}

static void DynEnt_GetEntityCountFromString( int *dynEntCount, const char *entityString, int *constraintCount )
{
	const char *ptr;
	const char *token;
	char key[MAX_QPATH];
	char val[MAX_QPATH];

	ptr = entityString;
	*dynEntCount = 0;
	*constraintCount = 0;

	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;
		for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
		{
			if ( token[0] == '}' )
				break;
			I_strncpyz( key, token, sizeof( key ) );
			token = Com_Parse( &ptr );
			if ( !ptr )
				break;
			I_strncpyz( val, token, sizeof( val ) );
			if ( !I_stricmp( key, "classname" ) )
			{
				if ( DynEnt_IsDynEntClassname( val ) )
					++(*dynEntCount);
				else if ( DynEnt_IsConstraintClassname( val ) )
					++(*constraintCount);
			}
		}
	}
}

static void DynEnt_BuildTargetEntityLists( void )
{
	const char *ptr;
	const char *token;
	char key[MAX_QPATH];
	char val[MAX_QPATH];
	TargetEntityInfo info;

	ptr = Com_EntityString( NULL );
	s_dynEntInfoCount = 0;
	s_scriptEntInfoCount = 0;
	s_infoNullCount = 0;
	s_ropeInfoCount = 0;

	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;
		Com_Memset( &info, 0, sizeof( info ) );
		bool isRope = false;
		bool isInfoNull = false;
		bool isScriptEnt = false;
		bool isDynEnt = false;
		for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
		{
			if ( token[0] == '}' )
				break;
			I_strncpyz( key, token, sizeof( key ) );
			token = Com_Parse( &ptr );
			if ( !ptr )
				break;
			I_strncpyz( val, token, sizeof( val ) );
			if ( !I_stricmp( key, "classname" ) )
			{
				if ( !I_stricmp( val, "rope" ) )
					isRope = true;
				else if ( !I_stricmp( val, "info_null" ) )
					isInfoNull = true;
				else if ( !I_stricmp( val, "script_model" ) )
					isScriptEnt = true;
				else if ( !I_stricmp( val, "script_brushmodel" ) )
					isScriptEnt = true;
				else if ( !I_stricmp( val, "dyn_model" ) )
					isDynEnt = true;
				else if ( !I_stricmp( val, "dyn_brushmodel" ) )
					isDynEnt = true;
			}
			else if ( !I_stricmp( key, "origin" ) )
			{
				sscanf( val, "%f %f %f", &info.origin[0], &info.origin[1], &info.origin[2] );
			}
			else if ( !I_stricmp( key, "angles" ) )
			{
				sscanf( val, "%f %f %f", &info.angles[0], &info.angles[1], &info.angles[2] );
			}
			else if ( !I_stricmp( key, "targetname" ) )
			{
				strcpy( info.targetname, val );
				info.targetnameStr = (unsigned short)SL_GetLowercaseString( info.targetname, 0 );
			}
			else if ( !I_stricmp( key, "target" ) )
			{
				strcpy( info.target, val );
			}
			else if ( !I_stricmp( key, "target2" ) )
			{
				strcpy( info.target2, val );
			}
		}
		if ( isRope )
			s_ropeInfos[s_ropeInfoCount++] = info;
		if ( isInfoNull )
			s_infoNulls[s_infoNullCount++] = info;
		if ( isScriptEnt )
			s_scriptEntInfos[s_scriptEntInfoCount++] = info;
		if ( isDynEnt )
			s_dynEntInfos[s_dynEntInfoCount++] = info;
	}
}

bool DynEnt_CreateConstraint( PhysConstraint *constraint, const ConstraintCreateParams *params )
{
	constraint->attach_point_type1 = ATTACH_POINT_WORLD;
	constraint->attach_point_type2 = ATTACH_POINT_WORLD;
	constraint->target_index1 = -1;
	constraint->target_index2 = -1;
	constraint->constraintHandle = 0;
	constraint->rope_index = -1;
	constraint->timeout = 0;
	constraint->type = CONSTRAINT_NONE;

	if ( !I_stricmp( "dyn_hingeconstraint", params->classname ) )
	{
		constraint->type = CONSTRAINT_HINGE;
		constraint->minAngle = params->min_angle;
		constraint->maxAngle = params->max_angle;
	}
	else if ( !I_stricmp( "dyn_pointconstraint", params->classname ) )
	{
		constraint->type = CONSTRAINT_POINT;
	}
	else if ( !I_stricmp( "rope", params->classname ) )
	{
		constraint->type = CONSTRAINT_ROPE;
		constraint->minAngle = params->width;
		if ( params->material[0] )
			constraint->material = Material_RegisterHandle( params->material, 8 );
		if ( params->spawnflags & 1 )
			constraint->flags |= 1;
	}

	constraint->targetname = (unsigned short)SL_GetLowercaseString( params->targetname, 0 );
	constraint->damp = params->damp;
	Vec3Copy( params->origin, constraint->pos );
	Vec3Copy( params->origin, constraint->pos2 );
	Vec3Copy( params->angles, constraint->dir );
	constraint->min_health = params->health;
	constraint->distance = params->length;
	constraint->scale[0] = params->force_scale;
	constraint->scale[1] = params->length_scale;

	if ( constraint->type == CONSTRAINT_ROPE )
	{
		for ( int i = 0; i < s_infoNullCount; ++i )
		{
			if ( strlen( s_infoNulls[i].targetname ) )
			{
				if ( !I_stricmp( s_infoNulls[i].targetname, params->target ) )
					Vec3Copy( s_infoNulls[i].origin, constraint->pos );
				else if ( !I_stricmp( s_infoNulls[i].targetname, params->target2 ) )
					Vec3Copy( s_infoNulls[i].origin, constraint->pos2 );
			}
		}
	}

	return true;
}

void DynEnt_LoadConstraints( ConstraintCreateParams *paramsList, PhysConstraint *constraints, int dynEntConstraintCount )
{
	const char *ptr;
	const char *token;
	char key[MAX_QPATH];
	char val[MAX_QPATH];
	int count;

	ptr = Com_EntityString( NULL );
	count = 0;
	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;
		bool isConstraint = false;
		Com_Memset( &paramsList[count], 0, sizeof( ConstraintCreateParams ) );
		for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
		{
			if ( token[0] == '}' )
				break;
			I_strncpyz( key, token, sizeof( key ) );
			token = Com_Parse( &ptr );
			if ( !ptr )
				break;
			I_strncpyz( val, token, sizeof( val ) );
			if ( !I_stricmp( key, "classname" ) )
			{
				isConstraint = DynEnt_IsConstraintClassname( val );
				if ( isConstraint )
					strcpy( paramsList[count].classname, val );
			}
			else if ( !I_stricmp( key, "origin" ) )
			{
				sscanf( val, "%f %f %f", &paramsList[count].origin[0], &paramsList[count].origin[1], &paramsList[count].origin[2] );
			}
			else if ( !I_stricmp( key, "angles" ) )
			{
				sscanf( val, "%f %f %f", &paramsList[count].angles[0], &paramsList[count].angles[1], &paramsList[count].angles[2] );
			}
			else if ( !I_stricmp( key, "health" ) )
			{
				paramsList[count].health = atoi( val );
			}
			else if ( !I_stricmp( key, "targetname" ) )
			{
				strcpy( paramsList[count].targetname, val );
			}
			else if ( !I_stricmp( key, "target" ) )
			{
				strcpy( paramsList[count].target, val );
			}
			else if ( !I_stricmp( key, "target2" ) )
			{
				strcpy( paramsList[count].target2, val );
			}
			else if ( !I_stricmp( key, "min_angle" ) )
			{
				paramsList[count].min_angle = (float)atof( val );
			}
			else if ( !I_stricmp( key, "max_angle" ) )
			{
				paramsList[count].max_angle = (float)atof( val );
			}
			else if ( !I_stricmp( key, "length" ) )
			{
				paramsList[count].length = (float)atof( val );
			}
			else if ( !I_stricmp( key, "length_scale" ) )
			{
				paramsList[count].length_scale = (float)atof( val );
			}
			else if ( !I_stricmp( key, "distance" ) )
			{
				paramsList[count].length = (float)atof( val );
			}
			else if ( !I_stricmp( key, "width" ) )
			{
				paramsList[count].width = (float)atof( val );
			}
			else if ( !I_stricmp( key, "force_scale" ) )
			{
				paramsList[count].force_scale = (float)atof( val );
			}
			else if ( !I_stricmp( key, "damp" ) )
			{
				paramsList[count].damp = (float)atof( val );
			}
			else if ( !I_stricmp( key, "material" ) )
			{
				strcpy( paramsList[count].material, val );
			}
			else if ( !I_stricmp( key, "spawnflags" ) )
			{
				paramsList[count].spawnflags = atoi( val );
			}
		}

		if ( isConstraint && DynEnt_CreateConstraint( &constraints[count], &paramsList[count] ) )
			++count;
	}
}

bool DynEnt_AttachConstraints( const char *targetname, const float origin[3], const float angles[3], AttachPointType attachType, const ConstraintCreateParams *paramsList, int constraintCount, int *outIndices )
{
	float mat[4][3];
	int attachCount;

	if ( !targetname[0] )
		return false;

	AnglesToAxis( angles, mat );
	Vec3Copy( origin, mat[3] );

	unsigned short targetnameStr = (unsigned short)SL_GetLowercaseString( targetname, 0 );
	attachCount = 0;

	for ( int i = 0; i < constraintCount; ++i )
	{
		PhysConstraint *c = &cm.constraints[i];
		if ( !I_stricmp( targetname, paramsList[i].target2 ) )
		{
			c->attach_point_type2 = attachType;
			c->target_ent2 = targetnameStr;
			MatrixTransposeTransformVector43( paramsList[i].origin, mat, c->pos2 );
			if ( outIndices )
				outIndices[attachCount++] = i;
		}
		if ( !I_stricmp( targetname, paramsList[i].target ) )
		{
			c->attach_point_type1 = attachType;
			c->target_ent1 = targetnameStr;
			MatrixTransposeTransformVector43( paramsList[i].origin, mat, c->pos );
			if ( outIndices )
				outIndices[attachCount++] = i;
		}

		for ( int j = 0; j < s_infoNullCount; ++j )
		{
			if ( !I_stricmp( s_infoNulls[j].target, targetname ) )
			{
				if ( !I_stricmp( s_infoNulls[j].targetname, paramsList[i].target2 ) )
				{
					c->attach_point_type2 = attachType;
					c->target_ent2 = targetnameStr;
					MatrixTransposeTransformVector43( s_infoNulls[j].origin, mat, c->pos2 );
					if ( outIndices )
						outIndices[attachCount++] = i;
				}
				if ( !I_stricmp( s_infoNulls[j].targetname, paramsList[i].target ) )
				{
					c->attach_point_type1 = attachType;
					c->target_ent1 = targetnameStr;
					MatrixTransposeTransformVector43( s_infoNulls[j].origin, mat, c->pos );
					if ( outIndices )
						outIndices[attachCount++] = i;
				}
			}
		}
	}

	return attachCount > 0;
}

/*
=============
DynEnt_AutoGenPhysPreset
=============
*/
PhysPreset *DynEnt_AutoGenPhysPreset( const DynEntityDef *dynEntDef, const DynEntityCreateParams *params )
{
	static PhysPreset *autoPhysPresets[256];
	static int numAutoPhysPresets;
	char nameBuf[32];

	if ( dynEntDef->xModel )
	{
		for ( int i = 0; i < numAutoPhysPresets; ++i )
		{
			PhysPreset *existing = autoPhysPresets[i];
			if ( existing->name && !I_stricmp( existing->name, dynEntDef->xModel->name ) )
				return existing;
		}
	}

	PhysPreset *preset = (PhysPreset *)Hunk_AllocInternal( sizeof( PhysPreset ) );
	memset( preset, 0, sizeof( PhysPreset ) );

	if ( dynEntDef->xModel )
	{
		preset->name = DynEnt_CopyString( dynEntDef->xModel->name );
	}
	else
	{
		sprintf( nameBuf, "%d", numAutoPhysPresets + 1 );
		preset->name = DynEnt_CopyString( nameBuf );
	}

	preset->sndAliasPrefix = DynEnt_CopyString( "" );
	autoPhysPresets[numAutoPhysPresets++] = preset;
	return preset;
}

/*
=============
DynEnt_CompareEntities
=============
*/
static int __cdecl DynEnt_CompareEntities( const void *ent0, const void *ent1 )
{
	const DynEntityDef *dynEntDef0 = (const DynEntityDef *)ent0;
	const DynEntityDef *dynEntDef1 = (const DynEntityDef *)ent1;

	int isModel0 = dynEntDef0->xModel != NULL;
	int isModel1 = dynEntDef1->xModel != NULL;
	int diff = isModel0 - isModel1;
	if ( diff )
		return diff;

	int clientOnly0 = dynEntProps[dynEntDef0->type].clientOnly != false;
	int clientOnly1 = dynEntProps[dynEntDef1->type].clientOnly != false;
	diff = clientOnly0 - clientOnly1;
	if ( diff )
		return diff;

	if ( isModel0 )
		return dynEntDef0->xModel < dynEntDef1->xModel ? -1 : 1;
	else
		return dynEntDef0->brushModel - dynEntDef1->brushModel;
}

void DynEnt_GetConstraintEndpoints( const PhysConstraint *c, float pos1[3], float pos2[3] )
{
	float mat[4][3];

	switch ( c->attach_point_type1 )
	{
	case ATTACH_POINT_WORLD:
		Vec3Copy( c->pos, pos1 );
		break;
	case ATTACH_POINT_DYNENT:
		for ( int i = 0; i < s_dynEntInfoCount; ++i )
		{
			if ( c->target_ent1 == s_dynEntInfos[i].targetnameStr )
			{
				AnglesToAxis( s_dynEntInfos[i].angles, mat );
				Vec3Copy( s_dynEntInfos[i].origin, mat[3] );
				MatrixTransformVector43( c->pos, mat, pos1 );
			}
		}
		break;
	case ATTACH_POINT_ENT:
		for ( int i = 0; i < s_scriptEntInfoCount; ++i )
		{
			if ( c->target_ent1 == s_scriptEntInfos[i].targetnameStr )
			{
				AnglesToAxis( s_scriptEntInfos[i].angles, mat );
				Vec3Copy( s_scriptEntInfos[i].origin, mat[3] );
				MatrixTransformVector43( c->pos, mat, pos1 );
			}
		}
		break;
	}

	switch ( c->attach_point_type2 )
	{
	case ATTACH_POINT_WORLD:
		Vec3Copy( c->pos2, pos2 );
		break;
	case ATTACH_POINT_DYNENT:
		for ( int i = 0; i < s_dynEntInfoCount; ++i )
		{
			if ( c->target_ent2 == s_dynEntInfos[i].targetnameStr )
			{
				AnglesToAxis( s_dynEntInfos[i].angles, mat );
				Vec3Copy( s_dynEntInfos[i].origin, mat[3] );
				MatrixTransformVector43( c->pos2, mat, pos2 );
			}
		}
		break;
	case ATTACH_POINT_ENT:
		for ( int i = 0; i < s_scriptEntInfoCount; ++i )
		{
			if ( c->target_ent2 == s_scriptEntInfos[i].targetnameStr )
			{
				AnglesToAxis( s_scriptEntInfos[i].angles, mat );
				Vec3Copy( s_scriptEntInfos[i].origin, mat[3] );
				MatrixTransformVector43( c->pos2, mat, pos2 );
			}
		}
		break;
	}
}

unsigned short DynEnt_GetEntityCount( DynEntityDrawType drawType )
{
	return cm.dynEntCount[drawType];
}

int DynEnt_GetId( unsigned short index, DynEntityDrawType drawType )
{
	if ( drawType == DYNENT_DRAW_MODEL )
		return index;
	return (unsigned short)(cm.originalDynEntCount + index + 256);
}

/*
=============
DynEnt_CreateEntity
=============
*/
static bool DynEnt_CreateEntity( DynEntityDef *dynEntDef, const DynEntityCreateParams *params, const ConstraintCreateParams *constraintParams, int constraintCount )
{
	Com_Memset( dynEntDef, 0, sizeof( DynEntityDef ) );

	if ( params->typeName[0] )
	{
		dynEntDef->type = DynEnt_GetType( params->typeName );
		if ( dynEntDef->type == DYNENT_TYPE_INVALID )
		{
			Com_Error( ERR_DROP, "Invalid Dyn Entity type [%s]\n", params->typeName );
			return false;
		}
	}
	else
	{
		dynEntDef->type = DYNENT_TYPE_CLUTTER;
	}

	if ( params->xModelName[0] == '*' )
	{
		unsigned int brushModel = atoi( params->xModelName + 1 );
		dynEntDef->brushModel = (unsigned short)brushModel;
		dynEntDef->contents = cm.cmodels[brushModel].leaf.brushContents | cm.cmodels[brushModel].leaf.terrainContents;
	}
	else
	{
		dynEntDef->xModel = R_RegisterModel( params->xModelName );
		if ( !dynEntDef->xModel )
		{
			Com_Error( ERR_DROP, "Couldn't find xmodel [%s] for Dyn Entity.\n", params->xModelName );
			return false;
		}
		dynEntDef->contents = XModelGetContents( dynEntDef->xModel );
		if ( dynEntDef->xModel->collLod < 0 )
		{
			Com_Error( ERR_DROP, "Dyn Entity xmodel [%s] has no collision LOD set.\n", params->xModelName );
			return false;
		}
	}

	if ( params->physModelName[0] == '*' )
	{
		int brushModel = atoi( params->physModelName + 1 );
		dynEntDef->physicsBrushModel = (unsigned short)brushModel;
	}

	if ( params->destroyFxFile[0] )
	{
		dynEntDef->destroyFx = FX_Register( params->destroyFxFile );
		if ( !dynEntDef->destroyFx )
		{
			Com_Error( ERR_DROP, "Couldn't find fx [%s] for Dyn Entity.\n", params->destroyFxFile );
			return false;
		}
	}

	if ( params->destroyPiecesFile[0] )
	{
		dynEntDef->destroyPieces = XModelPiecesRegister( params->destroyPiecesFile );
		if ( !dynEntDef->destroyPieces )
		{
			Com_Error( ERR_DROP, "Couldn't find pieces [%s] for Dyn Entity.\n", params->destroyPiecesFile );
			return false;
		}
	}

	dynEntDef->physPreset = NULL;
	if ( dynEntProps[dynEntDef->type].usePhysics )
	{
		if ( dynEntDef->xModel && dynEntDef->xModel->physPreset )
			dynEntDef->physPreset = dynEntDef->xModel->physPreset;
		if ( params->physPresetFile[0] )
			dynEntDef->physPreset = PhysPresetRegister( params->physPresetFile );
		if ( dynEntDef->physPreset && params->autoGenPhysPreset )
		{
			Com_PrintWarning( CON_CHANNEL_PHYS, "WARNING: auto generating new PhysPreset for dynent [%.1f,%.1f,%.1f] with preset [%s]\n",
				params->origin[0], params->origin[1], params->origin[2], dynEntDef->physPreset->name );
		}
		if ( params->autoGenPhysPreset )
		{
			PhysPreset *preset = DynEnt_AutoGenPhysPreset( dynEntDef, params );
			if ( preset )
				dynEntDef->physPreset = preset;
		}
		if ( !dynEntDef->physPreset )
		{
			dynEntDef->physPreset = PhysPresetRegister( "default" );
			if ( dynEntDef->xModel )
				Com_PrintError( CON_CHANNEL_PHYS, "ERROR: no physics preset specified for the DynEntity at [%.1f,%.1f,%.1f] with xModel [%s]\n",
					params->origin[0], params->origin[1], params->origin[2], params->xModelName );
			else
				Com_PrintError( CON_CHANNEL_PHYS, "ERROR: no physics preset specified for the DynEntity at [%.1f,%.1f,%.1f]\n",
					params->origin[0], params->origin[1], params->origin[2] );
		}
	}

	dynEntDef->targetname = (unsigned short)SL_GetLowercaseString( params->targetname, 0 );
	Vec3Copy( params->origin, dynEntDef->pose.origin );
	AnglesToQuat( params->angles, dynEntDef->pose.quat );
	Vec3Copy( params->centerOfMass, dynEntDef->mass.centerOfMass );
	dynEntDef->health = params->health;

	if ( params->startInPhysics )
		dynEntDef->flags |= 1;
	if ( params->autoActivate )
		dynEntDef->flags |= 2;
	if ( params->noBulletDamage )
		dynEntDef->flags |= 4;
	if ( params->noExplosiveDamage )
		dynEntDef->flags |= 8;
	if ( params->alwaysFloats )
		dynEntDef->flags |= 0x20;

	int constraintIndices[4] = { 255, 255, 255, 255 };
	DynEnt_AttachConstraints( params->targetname, params->origin, params->angles, ATTACH_POINT_DYNENT, constraintParams, constraintCount, constraintIndices );
	dynEntDef->physConstraints[0] = (unsigned char)constraintIndices[0];
	dynEntDef->physConstraints[1] = (unsigned char)constraintIndices[1];
	dynEntDef->physConstraints[2] = (unsigned char)constraintIndices[2];
	dynEntDef->physConstraints[3] = (unsigned char)constraintIndices[3];
	return true;
}

template< typename T >
static T *DynEnt_HunkAlloc( int count )
{
	T *buf = (T *)Hunk_AllocInternal( sizeof( T ) * count );
	Com_Memset( buf, 0, sizeof( T ) * count );
	return buf;
}

enum DynEntityCollType
{
	DYNENT_COLL_CLIENT_MODEL = 0,
	DYNENT_COLL_CLIENT_BRUSH = 1,
	DYNENT_COLL_SERVER_MODEL = 2,
	DYNENT_COLL_SERVER_BRUSH = 3,
	DYNENT_COLL_COUNT = 4
};
static inline DynEntityCollType DynEntGetClientCollType( DynEntityDrawType drawType )
{
	return (DynEntityCollType)drawType;
}
static inline DynEntityCollType DynEntGetServerCollType( DynEntityDrawType drawType )
{
	return (DynEntityCollType)(drawType + 2);
}
static inline DynEntityDef *DynEnt_GetEntityDef( unsigned short dynEntId, DynEntityDrawType drawType )
{
	return &cm.dynEntDefList[drawType][dynEntId];
}
/*
=============
DynEnt_LoadEntities
=============
*/
void DynEnt_LoadEntities( void )
{
	unsigned int drawType;
	DynEntityCollType collType;
	int dynEntIndex;
	DynEntityDef *dynEntDefList;
	int dynEntStringCount;
	ConstraintCreateParams constraintParams[255];
	DynEntityDef *dynEntDef;
	int dynEntCount;
	char key[64];
	DynEntityCreateParams params;
	const char *ptr;
	bool isDynEnt;
	const char *token;
	char val[64];

	DynEnt_BuildTargetEntityLists();

	memset( cm.dynEntCount, 0, sizeof( cm.dynEntCount ) );
	memset( cm.dynEntDefList, 0, sizeof( cm.dynEntDefList ) );
	memset( cm.dynEntPoseList, 0, sizeof( cm.dynEntPoseList ) );
	memset( cm.dynEntClientList, 0, sizeof( cm.dynEntClientList ) );
	memset( cm.dynEntServerList, 0, sizeof( cm.dynEntServerList ) );
	memset( cm.dynEntCollList, 0, sizeof( cm.dynEntCollList ) );
	memset( cm.dynEntCount, 0, sizeof( cm.dynEntCount ) );
	cm.constraints = NULL;

	DynEnt_GetEntityCountFromString( &dynEntStringCount, Com_EntityString( NULL ), &cm.num_constraints );
	if ( dynEntStringCount >= DYNENT_MAX_COUNT )
		Com_Error( ERR_DROP, "Found [%d] Dyn Entities, Max is [%d]\n", dynEntStringCount, DYNENT_MAX_COUNT - 1 );

	dynEntStringCount += 256;
	dynEntDefList = (DynEntityDef *)Hunk_AllocInternal( sizeof( DynEntityDef ) * dynEntStringCount );
	dynEntCount = 0;

	if ( cm.num_constraints )
	{
		cm.constraints = DynEnt_HunkAlloc<PhysConstraint>( cm.num_constraints );
		DynEnt_LoadConstraints( constraintParams, cm.constraints, cm.num_constraints );
	}

	ptr = Com_EntityString( NULL );
	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;
		isDynEnt = false;
		Com_Memset( &params, 0, sizeof( params ) );
		for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
		{
			if ( token[0] == '}' )
				break;
			I_strncpyz( key, token, sizeof( key ) );
			token = Com_Parse( &ptr );
			if ( !ptr )
				break;
			I_strncpyz( val, token, sizeof( val ) );

			if ( !I_stricmp( key, "classname" ) )
			{
				isDynEnt = DynEnt_IsDynEntClassname( val );
			}
			else if ( !I_stricmp( key, "type" ) )
			{
				strcpy( params.typeName, val );
			}
			else if ( !I_stricmp( key, "model" ) )
			{
				if ( Com_IsLegacyXModelName( val ) )
					strcpy( params.xModelName, val + DYNENT_LEGACY_XMODEL_PREFIX_LEN );
				else
					strcpy( params.xModelName, val );
			}
			else if ( !I_stricmp( key, "physicsmodel" ) )
			{
				if ( Com_IsLegacyXModelName( val ) )
					strcpy( params.physModelName, val + DYNENT_LEGACY_XMODEL_PREFIX_LEN );
				else
					strcpy( params.physModelName, val );
			}
			else if ( !I_stricmp( key, "destroyEfx" ) )
			{
				Com_StripExtension( val, params.destroyFxFile );
			}
			else if ( !I_stricmp( key, "destroyPieces" ) )
			{
				Com_StripExtension( val, params.destroyPiecesFile );
			}
			else if ( !I_stricmp( key, "origin" ) )
			{
				sscanf( val, "%f %f %f", &params.origin[0], &params.origin[1], &params.origin[2] );
			}
			else if ( !I_stricmp( key, "angles" ) )
			{
				sscanf( val, "%f %f %f", &params.angles[0], &params.angles[1], &params.angles[2] );
			}
			else if ( !I_stricmp( key, "health" ) )
			{
				params.health = atoi( val );
			}
			else if ( !I_stricmp( key, "physPreset" ) )
			{
				strcpy( params.physPresetFile, val );
			}
			else if ( !I_stricmp( key, "centerofmass" ) )
			{
				sscanf( val, "%f %f %f", &params.centerOfMass[0], &params.centerOfMass[1], &params.centerOfMass[2] );
			}
			else if ( !I_stricmp( key, "targetname" ) )
			{
				strcpy( params.targetname, val );
			}
			else if ( !I_stricmp( key, "spawnflags" ) )
			{
				int spawnflags = atoi( val );
				if ( spawnflags & 1 )
					params.startInPhysics = true;
				if ( spawnflags & 2 )
					params.autoActivate = true;
				if ( spawnflags & 4 )
					params.noBulletDamage = true;
				if ( spawnflags & 8 )
					params.noExplosiveDamage = true;
				if ( spawnflags & 0x10 )
					params.autoGenPhysPreset = true;
				if ( spawnflags & 0x20 )
					params.alwaysFloats = true;
			}
		}

		if ( isDynEnt && DynEnt_CreateEntity( &dynEntDefList[dynEntCount], &params, constraintParams, cm.num_constraints ) )
			++dynEntCount;
	}

	qsort( dynEntDefList, dynEntCount, sizeof( DynEntityDef ), DynEnt_CompareEntities );

	for ( dynEntIndex = 0; dynEntIndex < dynEntCount; ++dynEntIndex )
	{
		dynEntDef = &dynEntDefList[dynEntIndex];
		if ( dynEntDef->xModel )
		{
			drawType = DYNENT_DRAW_MODEL;
			dynEntDef->flags |= 0x200;
		}
		else
		{
			drawType = DYNENT_DRAW_BRUSH;
			dynEntDef->flags |= 0x400;
		}
		if ( !cm.dynEntDefList[drawType] )
			cm.dynEntDefList[drawType] = dynEntDef;
		collType = DynEntGetClientCollType( (DynEntityDrawType)drawType );
		++cm.dynEntCount[collType];
		collType = DynEntGetServerCollType( (DynEntityDrawType)drawType );
		++cm.dynEntCount[collType];
	}

	if ( !cm.dynEntDefList[DYNENT_DRAW_MODEL] )
		cm.dynEntDefList[DYNENT_DRAW_MODEL] = &dynEntDefList[dynEntCount];

	cm.originalDynEntCount = cm.dynEntCount[DYNENT_DRAW_MODEL];
	cm.dynEntCount[DYNENT_DRAW_MODEL] += DYNENT_EXTRA_RUNTIME_MODELS;
	for ( int i = cm.originalDynEntCount; i < cm.originalDynEntCount + DYNENT_EXTRA_RUNTIME_MODELS; ++i )
	{
		DynEntityDef *dynEntDef = DynEnt_GetEntityDef( (unsigned short)i, DYNENT_DRAW_MODEL );
		for ( int j = 0; j < 4; ++j )
			dynEntDef->physConstraints[j] = DYNENT_INVALID_CONSTRAINT;
	}

	for ( drawType = 0; drawType < DYNENT_DRAW_COUNT; ++drawType )
	{
		dynEntCount = DynEnt_GetEntityCount( (DynEntityDrawType)drawType );
		for ( unsigned short i = 0; i < dynEntCount; ++i )
		{
			DynEntityDef *dynEntDef = DynEnt_GetEntityDef( i, (DynEntityDrawType)drawType );
			for ( int j = 0; j < 4; ++j )
			{
				if ( dynEntDef->physConstraints[j] != DYNENT_INVALID_CONSTRAINT )
				{
					PhysConstraint *c = &cm.constraints[dynEntDef->physConstraints[j]];
					if ( c->attach_point_type1 == ATTACH_POINT_DYNENT && c->target_ent1 == dynEntDef->targetname )
						c->target_index1 = (unsigned short)DynEnt_GetId( i, (DynEntityDrawType)drawType );
					if ( c->attach_point_type2 == ATTACH_POINT_DYNENT && c->target_ent2 == dynEntDef->targetname )
						c->target_index2 = (unsigned short)DynEnt_GetId( i, (DynEntityDrawType)drawType );
				}
			}
		}
	}

	for ( int i = 0; i < s_scriptEntInfoCount; ++i )
	{
		DynEnt_AttachConstraints( s_scriptEntInfos[i].targetname, s_scriptEntInfos[i].origin, s_scriptEntInfos[i].angles, ATTACH_POINT_ENT, constraintParams, cm.num_constraints, NULL );
	}

	for ( int i = 0; i < cm.num_constraints; ++i )
	{
		PhysConstraint *c = &cm.constraints[i];
		if ( c->type == CONSTRAINT_ROPE )
		{
			if ( c->distance == 0.0f )
			{
				float endpoint1[3], endpoint2[3];
				DynEnt_GetConstraintEndpoints( c, endpoint1, endpoint2 );
				float lenSq = Vec3DistanceSq( endpoint2, endpoint1 );
				if ( lenSq > 0.01f )
					c->distance = (float)sqrt( lenSq );
				else
					c->distance = 100.0f;
			}
			if ( c->scale[1] != 0.0f )
				c->distance *= c->scale[1];
		}
	}

	for ( drawType = 0; drawType < DYNENT_DRAW_COUNT; ++drawType )
	{
		collType = DynEntGetClientCollType( (DynEntityDrawType)drawType );
		if ( cm.dynEntCount[collType] )
		{
			cm.dynEntPoseList[drawType] = DynEnt_HunkAlloc<DynEntityPose>( cm.dynEntCount[collType] );
			cm.dynEntClientList[drawType] = DynEnt_HunkAlloc<DynEntityClient>( cm.dynEntCount[collType] );
			cm.dynEntCollList[collType] = DynEnt_HunkAlloc<DynEntityColl>( cm.dynEntCount[collType] );
		}
		collType = DynEntGetServerCollType( (DynEntityDrawType)drawType );
		if ( cm.dynEntCount[collType] )
		{
			cm.dynEntServerList[drawType] = DynEnt_HunkAlloc<DynEntityServer>( cm.dynEntCount[collType] );
			cm.dynEntCollList[collType] = DynEnt_HunkAlloc<DynEntityColl>( cm.dynEntCount[collType] );
		}
	}
}
