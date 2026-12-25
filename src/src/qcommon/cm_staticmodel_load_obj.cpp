/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cm_local.h"
#include "../bgame/bg_weapon_states.h"
#include "../universal/q_shared.h"

int marker_cm_staticmodel_load_obj;
#include "../universal/q_parse.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../xanim/xmodel.h"

int Com_IsLegacyXModelName( const char *name );
const char *Com_EntityString( int *numEntityChars );
void *Hunk_Alloc( int size, const char *name, int type );
XModel *XModelRegister( const char *name );
int XModelCalcBaseBounds( const XModel *model, const float axis[3][3], float mins[3], float maxs[3] );

static void CM_InitStaticModel( cStaticModel_s *staticModel, float *origin, float *angles, float scale )
{
	float axis[3][3];

	Vec3Copy( origin, staticModel->origin );
	AnglesToAxis( angles, axis );
	MatrixTranspose( axis, staticModel->invScaledAxis );

	Vec3Scale( staticModel->invScaledAxis[0], 1.0f / scale, staticModel->invScaledAxis[0] );
	Vec3Scale( staticModel->invScaledAxis[1], 1.0f / scale, staticModel->invScaledAxis[1] );
	Vec3Scale( staticModel->invScaledAxis[2], 1.0f / scale, staticModel->invScaledAxis[2] );

	Vec3Scale( axis[0], scale, axis[0] );
	Vec3Scale( axis[1], scale, axis[1] );
	Vec3Scale( axis[2], scale, axis[2] );

	if ( XModelCalcBaseBounds( staticModel->xmodel, axis, staticModel->absmin, staticModel->absmax ) )
	{
		Vec3Add( staticModel->absmin, origin, staticModel->absmin );
		Vec3Add( staticModel->absmax, origin, staticModel->absmax );
	}
}

static bool CM_CreateStaticModel( cStaticModel_s *staticModel, const char *name, float *origin, float *angles, float scale )
{
	XModel *model;

	if ( !name || !name[0] )
		Com_Error( ERR_DROP, "Missing model name at %.0f %.0f %.0f", origin[0], origin[1], origin[2] );
	if ( scale == 0.0f )
		Com_Error( ERR_DROP, "Static model [%s] has scale of 0.0", name );

	model = XModelRegister( name );
	if ( !model )
		return false;
	if ( !model->collSurfs )
		return false;

	staticModel->xmodel = model;
	CM_InitStaticModel( staticModel, origin, angles, scale );
	return true;
}

void CM_LoadStaticModels( void )
{
	const char *ptr;
	const char *token;
	char key[64];
	char val[64];
	char name[64];
	float angles[3];
	float origin[3];
	float scale;
	int modelCount;

	ptr = Com_EntityString( NULL );
	cm.numStaticModels = 0;
	cm.staticModelList = NULL;

	modelCount = 0;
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
			if ( !I_stricmp( key, "classname" ) && !I_stricmp( val, "misc_model" ) )
				++modelCount;
		}
	}

	if ( !modelCount )
		return;

	cm.staticModelList = (cStaticModel_s *)Hunk_Alloc( sizeof( cStaticModel_s ) * modelCount, "CM_CreateStaticModel", 28 );

	ptr = Com_EntityString( NULL );
	for ( token = Com_Parse( &ptr ); ptr; token = Com_Parse( &ptr ) )
	{
		if ( token[0] != '{' )
			break;

		origin[2] = 0.0f;
		origin[1] = 0.0f;
		origin[0] = 0.0f;
		name[0] = '\0';
		angles[2] = 0.0f;
		int isModel = 0;
		angles[1] = 0.0f;
		angles[0] = 0.0f;
		scale = 1.0f;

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
				if ( !I_stricmp( val, "misc_model" ) )
					isModel = 1;
			}
			else if ( !I_stricmp( key, "model" ) )
			{
				if ( Com_IsLegacyXModelName( val ) )
					strcpy( name, val + 7 );
				else
					strcpy( name, val );
			}
			else if ( !I_stricmp( key, "origin" ) )
			{
				sscanf( val, "%f %f %f", &origin[0], &origin[1], &origin[2] );
			}
			else if ( !I_stricmp( key, "angles" ) )
			{
				sscanf( val, "%f %f %f", &angles[0], &angles[1], &angles[2] );
			}
			else if ( !I_stricmp( key, "modelscale" ) )
			{
				scale = (float)atof( val );
			}
		}

		if ( isModel && CM_CreateStaticModel( &cm.staticModelList[cm.numStaticModels], name, origin, angles, scale ) )
			++cm.numStaticModels;
	}
}
