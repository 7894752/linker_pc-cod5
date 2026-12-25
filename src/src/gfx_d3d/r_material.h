/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef R_MATERIAL_H
#define R_MATERIAL_H

#include "r_image.h"

struct IDirect3DVertexDeclaration9;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct Material;
struct MaterialPass;
struct MaterialTechnique;
struct MaterialTechniqueSet;
struct MaterialVertexDeclaration;
struct MaterialVertexShader;
struct MaterialPixelShader;
struct water_t;

enum MaterialTechniqueType
{
	TECHNIQUE_DEPTH_PREPASS = 0,
	TECHNIQUE_BUILD_FLOAT_Z = 1,
	TECHNIQUE_BUILD_SHADOWMAP_DEPTH = 2,
	TECHNIQUE_BUILD_SHADOWMAP_COLOR = 3,
	TECHNIQUE_UNLIT = 4,
	TECHNIQUE_EMISSIVE = 5,
	TECHNIQUE_EMISSIVE_SHADOW = 6,
	TECHNIQUE_EMISSIVE_REFLECTED = 7,
	TECHNIQUE_LIT_BEGIN = 8,
	TECHNIQUE_LIT = 8,
	TECHNIQUE_LIT_FADE = 9,
	TECHNIQUE_LIT_SUN = 10,
	TECHNIQUE_LIT_SUN_FADE = 11,
	TECHNIQUE_LIT_SUN_SHADOW = 12,
	TECHNIQUE_LIT_SUN_SHADOW_FADE = 13,
	TECHNIQUE_LIT_SPOT = 14,
	TECHNIQUE_LIT_SPOT_FADE = 15,
	TECHNIQUE_LIT_SPOT_SHADOW = 16,
	TECHNIQUE_LIT_SPOT_SHADOW_FADE = 17,
	TECHNIQUE_LIT_OMNI = 18,
	TECHNIQUE_LIT_OMNI_FADE = 19,
	TECHNIQUE_LIT_OMNI_SHADOW = 20,
	TECHNIQUE_LIT_OMNI_SHADOW_FADE = 21,
	TECHNIQUE_LIT_CHARRED = 22,
	TECHNIQUE_LIT_FADE_CHARRED = 23,
	TECHNIQUE_LIT_SUN_CHARRED = 24,
	TECHNIQUE_LIT_SUN_FADE_CHARRED = 25,
	TECHNIQUE_LIT_SUN_SHADOW_CHARRED = 26,
	TECHNIQUE_LIT_SUN_SHADOW_FADE_CHARRED = 27,
	TECHNIQUE_LIT_SPOT_CHARRED = 28,
	TECHNIQUE_LIT_SPOT_FADE_CHARRED = 29,
	TECHNIQUE_LIT_SPOT_SHADOW_CHARRED = 30,
	TECHNIQUE_LIT_SPOT_SHADOW_FADE_CHARRED = 31,
	TECHNIQUE_LIT_OMNI_CHARRED = 32,
	TECHNIQUE_LIT_OMNI_FADE_CHARRED = 33,
	TECHNIQUE_LIT_OMNI_SHADOW_CHARRED = 34,
	TECHNIQUE_LIT_OMNI_SHADOW_FADE_CHARRED = 35,
	TECHNIQUE_LIT_INSTANCED = 36,
	TECHNIQUE_LIT_INSTANCED_SUN = 37,
	TECHNIQUE_LIT_INSTANCED_SUN_SHADOW = 38,
	TECHNIQUE_LIT_INSTANCED_SPOT = 39,
	TECHNIQUE_LIT_INSTANCED_SPOT_SHADOW = 40,
	TECHNIQUE_LIT_INSTANCED_OMNI = 41,
	TECHNIQUE_LIT_INSTANCED_OMNI_SHADOW = 42,
	TECHNIQUE_LIT_END = 43,
	TECHNIQUE_LIGHT_SPOT = 43,
	TECHNIQUE_LIGHT_OMNI = 44,
	TECHNIQUE_LIGHT_SPOT_SHADOW = 45,
	TECHNIQUE_LIGHT_SPOT_CHARRED = 46,
	TECHNIQUE_LIGHT_OMNI_CHARRED = 47,
	TECHNIQUE_LIGHT_SPOT_SHADOW_CHARRED = 48,
	TECHNIQUE_FAKELIGHT_NORMAL = 49,
	TECHNIQUE_FAKELIGHT_VIEW = 50,
	TECHNIQUE_SUNLIGHT_PREVIEW = 51,
	TECHNIQUE_CASE_TEXTURE = 52,
	TECHNIQUE_WIREFRAME_SOLID = 53,
	TECHNIQUE_WIREFRAME_SHADED = 54,
	TECHNIQUE_SHADOWCOOKIE_CASTER = 55,
	TECHNIQUE_SHADOWCOOKIE_RECEIVER = 56,
	TECHNIQUE_DEBUG_BUMPMAP = 57,
	TECHNIQUE_DEBUG_BUMPMAP_INSTANCED = 58,
	TECHNIQUE_COUNT = 59,
	TECHNIQUE_TOTAL_COUNT = 60,
	TECHNIQUE_NONE = 255,
};


#define R_MATERIAL_VERTDECL_COUNT 17

struct GfxStateBits
{
	unsigned int loadBits[2];
};

struct GfxDrawSurfFields
{
	unsigned __int64 objectId : 16;
	unsigned __int64 fade : 4;
	unsigned __int64 customIndex : 5;
	unsigned __int64 reflectionProbeIndex : 8;
	unsigned __int64 materialSortedIndex : 11;
	unsigned __int64 prepass : 2;
	unsigned __int64 primaryLightIndex : 8;
	unsigned __int64 surfType : 4;
	unsigned __int64 primarySortKey : 6;
};

union GfxDrawSurf
{
	GfxDrawSurfFields fields;
	unsigned __int64 packed;
};

struct MaterialArgumentCodeConst
{
	unsigned short index;
	unsigned char firstRow;
	unsigned char rowCount;
};

union MaterialArgumentDef
{
	const float *literalConst;
	MaterialArgumentCodeConst codeConst;
	unsigned int codeSampler;
	unsigned int nameHash;
};

struct MaterialShaderArgument
{
	unsigned short type;
	unsigned short dest;
	MaterialArgumentDef u;
};

struct MaterialStreamRouting
{
	unsigned char source;
	unsigned char dest;
};

struct MaterialVertexStreamRouting
{
	MaterialStreamRouting data[16];
	IDirect3DVertexDeclaration9 *decl[R_MATERIAL_VERTDECL_COUNT];
};

struct MaterialVertexDeclaration
{
	unsigned char streamCount;
	bool hasOptionalSource;
	bool isLoaded;
	MaterialVertexStreamRouting routing;
};

struct GfxVertexShaderLoadDef
{
	unsigned int *program;
	unsigned short programSize;
	unsigned short loadForRenderer;
};

struct MaterialVertexShaderProgram
{
	IDirect3DVertexShader9 *vs;
	GfxVertexShaderLoadDef loadDef;
};

struct MaterialVertexShader
{
	const char *name;
	MaterialVertexShaderProgram prog;
};

struct GfxPixelShaderLoadDef
{
	unsigned int *program;
	unsigned short programSize;
	unsigned short loadForRenderer;
};

struct MaterialPixelShaderProgram
{
	IDirect3DPixelShader9 *ps;
	GfxPixelShaderLoadDef loadDef;
};

struct MaterialPixelShader
{
	const char *name;
	MaterialPixelShaderProgram prog;
};

struct MaterialPass
{
	MaterialVertexDeclaration *vertexDecl;
	MaterialVertexShader *vertexShader;
	MaterialPixelShader *pixelShader;
	unsigned char perPrimArgCount;
	unsigned char perObjArgCount;
	unsigned char stableArgCount;
	unsigned char customSamplerFlags;
	MaterialShaderArgument *args;
};

struct MaterialTechnique
{
	const char *name;
	unsigned short flags;
	unsigned short passCount;
	MaterialPass passArray[1];
};

struct MaterialTechniqueSet
{
	const char *name;
	unsigned char worldVertFormat;
	unsigned char unused[2];
	MaterialTechniqueSet *remappedTechniqueSet;
	MaterialTechnique *techniques[TECHNIQUE_COUNT];
};

union MaterialTextureDefInfo
{
	GfxImage *image;
	water_t *water;
};

struct MaterialTextureDef
{
	unsigned int nameHash;
	char nameStart;
	char nameEnd;
	unsigned char samplerState;
	unsigned char semantic;
	unsigned char isMatureContent;
	unsigned char reserved[3];
	MaterialTextureDefInfo u;
};

struct MaterialConstantDef
{
	unsigned int nameHash;
	char name[12];
	float literal[4];
};

struct MaterialInfo
{
	const char *name;
	unsigned char gameFlags;
	unsigned char sortKey;
	unsigned char textureAtlasRowCount;
	unsigned char textureAtlasColumnCount;
	GfxDrawSurf drawSurf;
	unsigned int surfaceTypeBits;
	unsigned int layeredSurfaceTypes;
	unsigned short hashIndex;
};

struct Material
{
	MaterialInfo info;
	unsigned char stateBitsEntry[TECHNIQUE_COUNT];
	unsigned char textureCount;
	unsigned char constantCount;
	unsigned char stateBitsCount;
	unsigned char stateFlags;
	unsigned char cameraRegion;
	MaterialTechniqueSet *techniqueSet;
	MaterialTextureDef *textureTable;
	MaterialConstantDef *constantTable;
	GfxStateBits *stateBitsTable;
};


struct WaterWritable
{
	float floatTime;
};

struct complex_t
{
	float real;
	float imag;
};

typedef complex_t complex_s;

struct water_t
{
	WaterWritable writable;
	complex_t *H0;
	float *wTerm;
	int M;
	int N;
	float Lx;
	float Lz;
	float gravity;
	float windvel;
	float winddir[2];
	float amplitude;
	float codeConstant[4];
	GfxImage *image;
};


#endif
