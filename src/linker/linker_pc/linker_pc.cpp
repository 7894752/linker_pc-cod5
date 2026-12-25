/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include "linker/linker.h"
#include <stddef.h>

#define IMAGE_LOADDEF_NO_MIPMAPS 2
#define IMAGE_LOADDEF_CUBEMAP    4
#define IMAGE_LOADDEF_3D         8

static const char *g_baseDir = "";

/*
=============
Linker_GetBaseDir
=============
*/
const char *Linker_GetBaseDir( void )
{
	return g_baseDir;
}

/*
=============
Linker_GetMaterialDir
=============
*/
const char *Linker_GetMaterialDir( void )
{
	return "materials/";
}

/*
=============
R_AllocStaticVertexBuffer
=============
*/
void *R_AllocStaticVertexBuffer( IDirect3DVertexBuffer9 **vb, int sizeInBytes, const char *name )
{
	return DB_AllocStream( sizeInBytes );
}

/*
=============
Image_AllocLoadDef
=============
*/
static void Image_AllocLoadDef( GfxImage *image, int flags, unsigned short width, unsigned short height, unsigned short depth, int levelCount, _D3DFORMAT format )
{
	unsigned int dataSize;

	image->width = width;
	image->height = height;
	image->depth = depth;

	if ( image->category == IMG_CATEGORY_AUTO_GENERATED || image->category == IMG_CATEGORY_LIGHTMAP )
		dataSize = Image_GetCardMemoryAmount( flags, format, width, height, depth );
	else
		dataSize = 0;

	image->texture.loadDef = (GfxImageLoadDef *)Hunk_AllocInternal( dataSize + offsetof( GfxImageLoadDef, data ) );
	image->texture.loadDef->levelCount = (unsigned char)levelCount;
	image->texture.loadDef->flags = (unsigned char)flags;
	image->texture.loadDef->dimensions[0] = width;
	image->texture.loadDef->dimensions[1] = height;
	image->texture.loadDef->dimensions[2] = depth;
	image->texture.loadDef->format = format;
	image->texture.loadDef->resourceSize = 0;
}

/*
=============
Image_Create2DTexture_PC
=============
*/
void Image_Create2DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat )
{
	int flags;

	assertWithInt( mipmapCount >= 0 && mipmapCount < 256, mipmapCount );
	flags = 0;
	if ( mipmapCount == 1 )
		flags = IMAGE_LOADDEF_NO_MIPMAPS;
	image->mapType = MAPTYPE_2D;
	Image_AllocLoadDef( image, flags, width, height, 1, mipmapCount, imageFormat );
}

/*
=============
Image_Create3DTexture_PC
=============
*/
void Image_Create3DTexture_PC( GfxImage *image, unsigned short width, unsigned short height, unsigned short depth, int mipmapCount, int imageFlags, _D3DFORMAT imageFormat )
{
	int flags;

	assertWithInt( mipmapCount >= 0 && mipmapCount < 256, mipmapCount );
	flags = IMAGE_LOADDEF_3D;
	if ( mipmapCount == 1 )
		flags = IMAGE_LOADDEF_3D | IMAGE_LOADDEF_NO_MIPMAPS;
	image->mapType = MAPTYPE_3D;
	Image_AllocLoadDef( image, flags, width, height, depth, mipmapCount, imageFormat );
}

/*
=============
Image_CreateCubeTexture_PC
=============
*/
void Image_CreateCubeTexture_PC( GfxImage *image, unsigned short edgeLen, int mipmapCount, _D3DFORMAT imageFormat )
{
	int flags;

	assertWithInt( mipmapCount >= 0 && mipmapCount < 256, mipmapCount );
	flags = IMAGE_LOADDEF_CUBEMAP;
	if ( mipmapCount == 1 )
		flags = IMAGE_LOADDEF_CUBEMAP | IMAGE_LOADDEF_NO_MIPMAPS;
	image->mapType = MAPTYPE_CUBE;
	Image_AllocLoadDef( image, flags, edgeLen, edgeLen, 1, mipmapCount, imageFormat );
}
