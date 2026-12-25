/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include "../universal/assertive.h"
#include "../universal/q_shared.h"

#include "r_material.h"

#define MTL_MAX_PIXEL_LITERAL_CONSTS 16
#define MTL_MAX_PIXEL_CODE_CONSTS    256
#define MTL_ARG_TYPE_CODE_PIXEL      5
#define MTL_ARG_TYPE_LITERAL_CONST   6
#define MTL_ARG_TYPE_INLINE_LITERAL  7

struct GfxPixelLiteralConsts
{
	unsigned int count;
	unsigned short dest[MTL_MAX_PIXEL_LITERAL_CONSTS];
	const float *value[MTL_MAX_PIXEL_LITERAL_CONSTS];
};

/*
=============
R_RegisterShaderConst
=============
*/
static void R_RegisterShaderConst( unsigned int dest, const float *value, GfxPixelLiteralConsts *consts )
{
	unsigned int index;

	bcsanityCheck( consts->count, ARRAY_COUNT( consts->dest ) );
	index = consts->count;
	while ( index )
	{
		if ( consts->dest[index - 1] <= dest )
			break;
		--index;
		consts->dest[index + 1] = consts->dest[index];
		consts->value[index + 1] = consts->value[index];
	}
	consts->dest[index] = (unsigned short)dest;
	consts->value[index] = value;
	++consts->count;
}

/*
=============
R_GetPixelLiteralConsts
=============
*/
void R_GetPixelLiteralConsts( const Material *mtl, const MaterialPass *pass, GfxPixelLiteralConsts *consts )
{
	unsigned int argCount;
	const MaterialShaderArgument *arg;

	consts->count = 0;
	argCount = pass->stableArgCount;
	if ( !argCount )
		return;
	arg = &pass->args[pass->perPrimArgCount + pass->perObjArgCount];
	while ( arg->type < MTL_ARG_TYPE_LITERAL_CONST )
	{
		++arg;
		if ( !--argCount )
			return;
	}
	const MaterialConstantDef *constDef = mtl->constantTable;
	while ( arg->type == MTL_ARG_TYPE_LITERAL_CONST )
	{
		while ( constDef->nameHash != arg->u.nameHash )
		{
			++constDef;
			assert( constDef != &mtl->constantTable[mtl->constantCount] );
		}
		R_RegisterShaderConst( arg->dest, constDef->literal, consts );
		++arg;
		if ( !--argCount )
			return;
	}
	while ( arg->type == MTL_ARG_TYPE_INLINE_LITERAL )
	{
		R_RegisterShaderConst( arg->dest, arg->u.literalConst, consts );
		++arg;
		if ( !--argCount )
			return;
	}
}

/*
=============
R_ComparePixelConsts
=============
*/
int R_ComparePixelConsts( const Material *const mtl[2], const MaterialPass *const pass[2] )
{
	unsigned int pixelConstsCount[2];
	GfxPixelLiteralConsts pixelLiteralConsts[2];
	unsigned short pixelConsts[2][MTL_MAX_PIXEL_CODE_CONSTS];

	for ( int i = 0; i < 2; ++i )
	{
		pixelConstsCount[i] = 0;
		pixelLiteralConsts[i].count = 0;
		const MaterialShaderArgument *arg = &pass[i]->args[pass[i]->perObjArgCount + pass[i]->perPrimArgCount];
		unsigned int argCount = pass[i]->stableArgCount;
		if ( !argCount )
			continue;
		while ( arg->type < MTL_ARG_TYPE_CODE_PIXEL )
		{
			++arg;
			if ( !--argCount )
				break;
		}
		if ( !argCount )
			continue;
		while ( arg->type == MTL_ARG_TYPE_CODE_PIXEL )
		{
			bcassert( pixelConstsCount[i], ARRAY_COUNT( pixelConsts[i] ) );
			pixelConsts[i][pixelConstsCount[i]++] = arg->u.codeConst.index;
			++arg;
			if ( !--argCount )
				break;
		}
		if ( argCount )
			R_GetPixelLiteralConsts( mtl[i], pass[i], &pixelLiteralConsts[i] );
	}

	int diff = pixelConstsCount[0] - pixelConstsCount[1];
	if ( diff )
		return diff;
	for ( unsigned int i = 0; i < pixelConstsCount[0]; ++i )
	{
		diff = pixelConsts[0][i] - pixelConsts[1][i];
		if ( diff )
			return diff;
	}
	diff = pixelLiteralConsts[0].count - pixelLiteralConsts[1].count;
	if ( diff )
		return diff;
	for ( unsigned int i = 0; i < pixelLiteralConsts[0].count; ++i )
	{
		diff = pixelLiteralConsts[0].dest[i] - pixelLiteralConsts[1].dest[i];
		if ( diff )
			return diff;
		const float *lit1 = pixelLiteralConsts[1].value[i];
		const float *lit0 = pixelLiteralConsts[0].value[i];
		for ( int j = 0; j < 4; ++j )
		{
			if ( lit0[j] < lit1[j] )
				return -1;
			if ( lit0[j] > lit1[j] )
				return 1;
		}
	}
	return 0;
}

#include "../universal/com_vector.h"

/*
=============
R_EqualLiteralConsts
=============
*/
bool R_EqualLiteralConsts( const float *a, const float *b )
{
	return Vec4Compare( a, b ) != 0;
}
