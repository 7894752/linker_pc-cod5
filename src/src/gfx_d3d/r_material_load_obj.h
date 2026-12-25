/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef R_MATERIAL_LOAD_OBJ_H
#define R_MATERIAL_LOAD_OBJ_H

#include <d3d9.h>
#include <d3dx9.h>
#include "../universal/assertive.h"
#include "../universal/q_shared.h"
#include "../universal/dvar.h"
#include "../universal/com_files.h"
#include "../database/db_assetheader.h"

#include "r_image.h"

struct Material;
struct MaterialPass;
struct MaterialTechnique;
struct MaterialTechniqueSet;
struct MaterialVertexDeclaration;
struct MaterialVertexShader;
struct MaterialPixelShader;
struct MaterialStateMap;
struct water_t;

enum GfxRenderer
{
	GFX_RENDERER_SHADER_2 = 0,
	GFX_RENDERER_SHADER_3 = 1,
	GFX_RENDERER_COUNT = 2,
	GFX_RENDERER_UNSPECIFIED = 2,
};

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

enum MaterialUpdateFrequency
{
	MTL_UPDATE_PER_PRIM = 0,
	MTL_UPDATE_PER_OBJECT = 1,
	MTL_UPDATE_RARELY = 2,
	MTL_UPDATE_CUSTOM = 3,
};

enum MaterialShaderType
{
	MTL_VERTEX_SHADER = 0,
	MTL_PIXEL_SHADER = 1,
};

enum MaterialWorldVertexFormat
{
	MTL_WORLDVERT_TEX_1_NRM_1 = 0,
	MTL_WORLDVERT_TEX_2_NRM_1 = 1,
	MTL_WORLDVERT_TEX_2_NRM_2 = 2,
	MTL_WORLDVERT_TEX_3_NRM_1 = 3,
	MTL_WORLDVERT_TEX_3_NRM_2 = 4,
	MTL_WORLDVERT_TEX_3_NRM_3 = 5,
	MTL_WORLDVERT_TEX_4_NRM_1 = 6,
	MTL_WORLDVERT_TEX_4_NRM_2 = 7,
	MTL_WORLDVERT_TEX_4_NRM_3 = 8,
	MTL_WORLDVERT_TEX_5_NRM_1 = 9,
	MTL_WORLDVERT_TEX_5_NRM_2 = 10,
	MTL_WORLDVERT_TEX_5_NRM_3 = 11,
};

enum MaterialVertexDeclType
{
	VERTDECL_GENERIC = 0,
	VERTDECL_PACKED = 1,
	VERTDECL_WORLD = 2,
	VERTDECL_WORLD_T1N0 = 3,
	VERTDECL_WORLD_T1N1 = 4,
	VERTDECL_WORLD_T2N0 = 5,
	VERTDECL_WORLD_T2N1 = 6,
	VERTDECL_WORLD_T2N2 = 7,
	VERTDECL_WORLD_T3N0 = 8,
	VERTDECL_WORLD_T3N1 = 9,
	VERTDECL_WORLD_T3N2 = 10,
	VERTDECL_WORLD_T4N0 = 11,
	VERTDECL_WORLD_T4N1 = 12,
	VERTDECL_WORLD_T4N2 = 13,
	VERTDECL_POS_TEX = 14,
	VERTDECL_STATICMODELCACHE = 15,
	VERTDECL_WATER = 16,
	VERTDECL_COUNT = 17,
};

enum MaterialTextureSource
{
	TEXTURE_SRC_CODE_BLACK = 0,
	TEXTURE_SRC_CODE_WHITE = 1,
	TEXTURE_SRC_CODE_IDENTITY_NORMAL_MAP = 2,
	TEXTURE_SRC_CODE_MODEL_LIGHTING = 3,
	TEXTURE_SRC_CODE_LIGHTMAP_PRIMARY = 4,
	TEXTURE_SRC_CODE_LIGHTMAP_SECONDARY = 5,
	TEXTURE_SRC_CODE_SHADOWCOOKIE = 6,
	TEXTURE_SRC_CODE_SHADOWMAP_SUN = 7,
	TEXTURE_SRC_CODE_SHADOWMAP_SPOT = 8,
	TEXTURE_SRC_CODE_FEEDBACK = 9,
	TEXTURE_SRC_CODE_RESOLVED_POST_SUN = 10,
	TEXTURE_SRC_CODE_RESOLVED_SCENE = 11,
	TEXTURE_SRC_CODE_POST_EFFECT_SRC = 12,
	TEXTURE_SRC_CODE_POST_EFFECT_GODRAYS = 13,
	TEXTURE_SRC_CODE_POST_EFFECT_0 = 14,
	TEXTURE_SRC_CODE_POST_EFFECT_1 = 15,
	TEXTURE_SRC_CODE_SKY = 16,
	TEXTURE_SRC_CODE_LIGHT_ATTENUATION = 17,
	TEXTURE_SRC_CODE_DYNAMIC_SHADOWS = 18,
	TEXTURE_SRC_CODE_OUTDOOR = 19,
	TEXTURE_SRC_CODE_FLOATZ = 20,
	TEXTURE_SRC_CODE_PROCESSED_FLOATZ = 21,
	TEXTURE_SRC_CODE_RAW_FLOATZ = 22,
	TEXTURE_SRC_CODE_HALF_PARTICLE_COLOR = 23,
	TEXTURE_SRC_CODE_HALF_PARTICLE_DEPTH = 24,
	TEXTURE_SRC_CODE_CASE_TEXTURE = 25,
	TEXTURE_SRC_CODE_CINEMATIC_Y = 26,
	TEXTURE_SRC_CODE_CINEMATIC_CR = 27,
	TEXTURE_SRC_CODE_CINEMATIC_CB = 28,
	TEXTURE_SRC_CODE_CINEMATIC_A = 29,
	TEXTURE_SRC_CODE_REFLECTION_PROBE = 30,
	TEXTURE_SRC_CODE_TERRAIN_SCORCH_0 = 31,
	TEXTURE_SRC_CODE_TERRAIN_SCORCH_1 = 32,
	TEXTURE_SRC_CODE_TERRAIN_SCORCH_2 = 33,
	TEXTURE_SRC_CODE_TERRAIN_SCORCH_3 = 34,
	TEXTURE_SRC_CODE_TERRAIN_SCORCH_4 = 35,
	TEXTURE_SRC_CODE_COUNT = 36,
};

enum
{
	CONST_SRC_CODE_LIGHT_POSITION = 0,
	CONST_SRC_CODE_LIGHT_DIFFUSE = 1,
	CONST_SRC_CODE_LIGHT_SPECULAR = 2,
	CONST_SRC_CODE_LIGHT_SPOTDIR = 3,
	CONST_SRC_CODE_LIGHT_SPOTFACTORS = 4,
	CONST_SRC_CODE_NEARPLANE_ORG = 5,
	CONST_SRC_CODE_NEARPLANE_DX = 6,
	CONST_SRC_CODE_NEARPLANE_DY = 7,
	CONST_SRC_CODE_SHADOW_PARMS = 8,
	CONST_SRC_CODE_SHADOWMAP_POLYGON_OFFSET = 9,
	CONST_SRC_CODE_RENDER_TARGET_SIZE = 10,
	CONST_SRC_CODE_LIGHT_FALLOFF_PLACEMENT = 11,
	CONST_SRC_CODE_DOF_EQUATION_VIEWMODEL_AND_FAR_BLUR = 12,
	CONST_SRC_CODE_DOF_EQUATION_SCENE = 13,
	CONST_SRC_CODE_DOF_LERP_SCALE = 14,
	CONST_SRC_CODE_DOF_LERP_BIAS = 15,
	CONST_SRC_CODE_DOF_ROW_DELTA = 16,
	CONST_SRC_CODE_PARTICLE_CLOUD_COLOR = 17,
	CONST_SRC_CODE_GAMETIME = 18,
	CONST_SRC_CODE_ALPHA_FADE = 19,
	CONST_SRC_CODE_PIXEL_COST_FRACS = 20,
	CONST_SRC_CODE_PIXEL_COST_DECODE = 21,
	CONST_SRC_CODE_FILTER_TAP_0 = 22,
	CONST_SRC_CODE_FILTER_TAP_1 = 23,
	CONST_SRC_CODE_FILTER_TAP_2 = 24,
	CONST_SRC_CODE_FILTER_TAP_3 = 25,
	CONST_SRC_CODE_FILTER_TAP_4 = 26,
	CONST_SRC_CODE_FILTER_TAP_5 = 27,
	CONST_SRC_CODE_FILTER_TAP_6 = 28,
	CONST_SRC_CODE_FILTER_TAP_7 = 29,
	CONST_SRC_CODE_COLOR_MATRIX_R = 30,
	CONST_SRC_CODE_COLOR_MATRIX_G = 31,
	CONST_SRC_CODE_COLOR_MATRIX_B = 32,
	CONST_SRC_CODE_SHADOWMAP_SWITCH_PARTITION = 33,
	CONST_SRC_CODE_SHADOWMAP_SCALE = 34,
	CONST_SRC_CODE_ZNEAR = 35,
	CONST_SRC_CODE_SUN_POSITION = 36,
	CONST_SRC_CODE_SUN_DIFFUSE = 37,
	CONST_SRC_CODE_SUN_SPECULAR = 38,
	CONST_SRC_CODE_LIGHTING_LOOKUP_SCALE = 39,
	CONST_SRC_CODE_DEBUG_BUMPMAP = 40,
	CONST_SRC_CODE_MATERIAL_COLOR = 41,
	CONST_SRC_CODE_FOG = 42,
	CONST_SRC_CODE_FOG_COLOR = 43,
	CONST_SRC_CODE_GLOW_SETUP = 44,
	CONST_SRC_CODE_GLOW_APPLY = 45,
	CONST_SRC_CODE_COLOR_BIAS = 46,
	CONST_SRC_CODE_COLOR_TINT_BASE = 47,
	CONST_SRC_CODE_COLOR_TINT_DELTA = 48,
	CONST_SRC_CODE_OUTDOOR_FEATHER_PARMS = 49,
	CONST_SRC_CODE_SKY_TRANSITION = 50,
	CONST_SRC_CODE_ENVMAP_PARMS = 51,
	CONST_SRC_CODE_SPOT_SHADOWMAP_PIXEL_ADJUST = 52,
	CONST_SRC_CODE_CLIP_SPACE_LOOKUP_SCALE = 53,
	CONST_SRC_CODE_CLIP_SPACE_LOOKUP_OFFSET = 54,
	CONST_SRC_CODE_PARTICLE_CLOUD_MATRIX = 55,
	CONST_SRC_CODE_DEPTH_FROM_CLIP = 56,
	CONST_SRC_CODE_CODE_MESH_ARG_0 = 57,
	CONST_SRC_CODE_CODE_MESH_ARG_1 = 58,
	CONST_SRC_CODE_BASE_LIGHTING_COORDS = 59,
	CONST_SRC_CODE_WIND_DIRECTION = 60,
	CONST_SRC_CODE_WATER_PARMS = 61,
	CONST_SRC_CODE_GRASS_PARMS = 62,
	CONST_SRC_CODE_GRASS_FORCE_0 = 63,
	CONST_SRC_CODE_GRASS_FORCE_1 = 64,
	CONST_SRC_CODE_GRASS_FORCE_0_EX = 65,
	CONST_SRC_CODE_GRASS_FORCE_1_EX = 66,
	CONST_SRC_CODE_GRASS_WIND_FORCE_0 = 67,
	CONST_SRC_CODE_MOTIONBLUR_DIRECTION_AND_MAGNITUDE = 68,
	CONST_SRC_CODE_FLAME_DISTORTION = 69,
	CONST_SRC_CODE_BLOOM_SCALE = 70,
	CONST_SRC_CODE_OVERLAY_TEXCOORD = 71,
	CONST_SRC_CODE_COLOR_BIAS_1 = 72,
	CONST_SRC_CODE_COLOR_TINT_BASE_1 = 73,
	CONST_SRC_CODE_COLOR_TINT_DELTA_1 = 74,
	CONST_SRC_CODE_FADE_EFFECT = 75,
	CONST_SRC_CODE_VIEWPORT_DIMENSIONS = 76,
	CONST_SRC_CODE_FRAMEBUFFER_READ = 77,
	CONST_SRC_CODE_VARIANT_WIND_SPRING_0 = 78,
	CONST_SRC_CODE_DESTRUCTIBLE_PARMS = 94,
	CONST_SRC_CODE_CLOUD_WORLD_AREA = 95,
	CONST_SRC_CODE_WATER_SCROLL = 96,
	CONST_SRC_CODE_CROSS_FADE_ALPHA = 97,
	CONST_SRC_CODE_CHARACTER_CHARRED_AMOUNT = 98,
	CONST_SRC_CODE_TREE_CANOPY_PARMS = 99,
	CONST_SRC_CODE_MARKS_HIT_NORMAL = 100,
	CONST_SRC_CODE_POSTFX_CONTROL_0 = 101,
	CONST_SRC_CODE_POSTFX_CONTROL_1 = 102,
	CONST_SRC_CODE_CINEMATIC_BLUR_BOX = 103,
	CONST_SRC_CODE_CINEMATIC_BLUR_BOX_2 = 104,
	CONST_SRC_FIRST_CODE_MATRIX = 105,
	CONST_SRC_CODE_WORLD_MATRIX = 105,
	CONST_SRC_CODE_INVERSE_WORLD_MATRIX = 106,
	CONST_SRC_CODE_TRANSPOSE_WORLD_MATRIX = 107,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_MATRIX = 108,
	CONST_SRC_CODE_VIEW_MATRIX = 109,
	CONST_SRC_CODE_INVERSE_VIEW_MATRIX = 110,
	CONST_SRC_CODE_TRANSPOSE_VIEW_MATRIX = 111,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_VIEW_MATRIX = 112,
	CONST_SRC_CODE_PROJECTION_MATRIX = 113,
	CONST_SRC_CODE_INVERSE_PROJECTION_MATRIX = 114,
	CONST_SRC_CODE_TRANSPOSE_PROJECTION_MATRIX = 115,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_PROJECTION_MATRIX = 116,
	CONST_SRC_CODE_WORLD_VIEW_MATRIX = 117,
	CONST_SRC_CODE_INVERSE_WORLD_VIEW_MATRIX = 118,
	CONST_SRC_CODE_TRANSPOSE_WORLD_VIEW_MATRIX = 119,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_VIEW_MATRIX = 120,
	CONST_SRC_CODE_VIEW_PROJECTION_MATRIX = 121,
	CONST_SRC_CODE_INVERSE_VIEW_PROJECTION_MATRIX = 122,
	CONST_SRC_CODE_TRANSPOSE_VIEW_PROJECTION_MATRIX = 123,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_VIEW_PROJECTION_MATRIX = 124,
	CONST_SRC_CODE_WORLD_VIEW_PROJECTION_MATRIX = 125,
	CONST_SRC_CODE_INVERSE_WORLD_VIEW_PROJECTION_MATRIX = 126,
	CONST_SRC_CODE_TRANSPOSE_WORLD_VIEW_PROJECTION_MATRIX = 127,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_VIEW_PROJECTION_MATRIX = 128,
	CONST_SRC_CODE_SHADOW_LOOKUP_MATRIX = 129,
	CONST_SRC_CODE_INVERSE_SHADOW_LOOKUP_MATRIX = 130,
	CONST_SRC_CODE_TRANSPOSE_SHADOW_LOOKUP_MATRIX = 131,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_SHADOW_LOOKUP_MATRIX = 132,
	CONST_SRC_CODE_WORLD_OUTDOOR_LOOKUP_MATRIX = 133,
	CONST_SRC_CODE_INVERSE_WORLD_OUTDOOR_LOOKUP_MATRIX = 134,
	CONST_SRC_CODE_TRANSPOSE_WORLD_OUTDOOR_LOOKUP_MATRIX = 135,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_WORLD_OUTDOOR_LOOKUP_MATRIX = 136,
	CONST_SRC_CODE_MODEL_WORLD_TO_OBJECT_MATRIX = 137,
	CONST_SRC_CODE_INVERSE_MODEL_WORLD_TO_OBJECT_MATRIX = 138,
	CONST_SRC_CODE_TRANSPOSE_MODEL_WORLD_TO_OBJECT_MATRIX = 139,
	CONST_SRC_CODE_INVERSE_TRANSPOSE_MODEL_WORLD_TO_OBJECT_MATRIX = 140,
	CONST_SRC_TOTAL_COUNT = 141,
	CONST_SRC_NONE = 142,
};

enum
{
	MTL_ARG_MATERIAL_VERTEX_CONST = 0,
	MTL_ARG_LITERAL_VERTEX_CONST = 1,
	MTL_ARG_MATERIAL_PIXEL_SAMPLER = 2,
	MTL_ARG_CODE_PRIM_BEGIN = 3,
	MTL_ARG_CODE_VERTEX_CONST = 3,
	MTL_ARG_CODE_PIXEL_SAMPLER = 4,
	MTL_ARG_CODE_PIXEL_CONST = 5,
	MTL_ARG_CODE_PRIM_END = 6,
	MTL_ARG_MATERIAL_PIXEL_CONST = 6,
	MTL_ARG_LITERAL_PIXEL_CONST = 7,
	MLT_ARG_COUNT = 8,
};

enum
{
	STREAM_SRC_POSITION = 0,
	STREAM_SRC_COLOR = 1,
	STREAM_SRC_TEXCOORD_0 = 2,
	STREAM_SRC_NORMAL = 3,
	STREAM_SRC_TANGENT = 4,
	STREAM_SRC_OPTIONAL_BEGIN = 5,
	STREAM_SRC_PRE_OPTIONAL_BEGIN = 4,
	STREAM_SRC_TEXCOORD_1 = 5,
	STREAM_SRC_TEXCOORD_2 = 6,
	STREAM_SRC_NORMAL_TRANSFORM_0 = 7,
	STREAM_SRC_NORMAL_TRANSFORM_1 = 8,
	STREAM_SRC_BLENDWEIGHT = 9,
	STREAM_SRC_COUNT = 10,
};

enum
{
	STREAM_DEST_POSITION = 0,
	STREAM_DEST_NORMAL = 1,
	STREAM_DEST_COLOR_0 = 2,
	STREAM_DEST_COLOR_1 = 3,
	STREAM_DEST_DEPTH = 4,
	STREAM_DEST_TEXCOORD_0 = 5,
	STREAM_DEST_TEXCOORD_1 = 6,
	STREAM_DEST_TEXCOORD_2 = 7,
	STREAM_DEST_TEXCOORD_3 = 8,
	STREAM_DEST_TEXCOORD_4 = 9,
	STREAM_DEST_TEXCOORD_5 = 10,
	STREAM_DEST_TEXCOORD_6 = 11,
	STREAM_DEST_TEXCOORD_7 = 12,
	STREAM_DEST_BLENDWEIGHT = 13,
	STREAM_DEST_COUNT = 14,
};

enum
{
	CAMERA_REGION_LIT = 0,
	CAMERA_REGION_DECAL = 1,
	CAMERA_REGION_EMISSIVE = 2,
	CAMERA_REGION_COUNT = 3,
	CAMERA_REGION_NONE = 3,
};

enum
{
	TS_2D = 0,
	TS_FUNCTION = 1,
	TS_COLOR_MAP = 2,
	TS_UNUSED_1 = 3,
	TS_UNUSED_2 = 4,
	TS_NORMAL_MAP = 5,
	TS_UNUSED_3 = 6,
	TS_UNUSED_4 = 7,
	TS_SPECULAR_MAP = 8,
	TS_UNUSED_5 = 9,
	TS_UNUSED_6 = 10,
	TS_WATER_MAP = 11,
};

enum
{
	SAMPLER_FILTER_SHIFT = 0,
	SAMPLER_FILTER_NEAREST = 1,
	SAMPLER_FILTER_LINEAR = 2,
	SAMPLER_FILTER_ANISO2X = 3,
	SAMPLER_FILTER_ANISO4X = 4,
	SAMPLER_FILTER_MASK = 7,
	SAMPLER_MIPMAP_SHIFT = 3,
	SAMPLER_MIPMAP_DISABLED = 0,
	SAMPLER_MIPMAP_NEAREST = 8,
	SAMPLER_MIPMAP_LINEAR = 16,
	SAMPLER_MIPMAP_MASK = 24,
	SAMPLER_CLAMP_U = 32,
	SAMPLER_CLAMP_V = 64,
	SAMPLER_CLAMP_W = 128,
	SAMPLER_CLAMP_MASK = 224,
};

enum
{
	GFXS0_SRCBLEND_RGB_SHIFT = 0,
	GFXS0_SRCBLEND_RGB_MASK = 0x0000000F,
	GFXS0_DSTBLEND_RGB_SHIFT = 4,
	GFXS0_DSTBLEND_RGB_MASK = 0x000000F0,
	GFXS0_BLENDOP_RGB_SHIFT = 8,
	GFXS0_BLENDOP_RGB_MASK = 0x00000700,
	GFXS0_BLEND_RGB_MASK = 0x000007FF,
	GFXS0_ATEST_DISABLE = 0x00000800,
	GFXS0_ATEST_GT_0 = 0x00001000,
	GFXS0_ATEST_LT_128 = 0x00002000,
	GFXS0_ATEST_GE_128 = 0x00003000,
	GFXS0_ATEST_MASK = 0x00003000,
	GFXS0_CULL_SHIFT = 14,
	GFXS0_CULL_NONE = 0x00004000,
	GFXS0_CULL_BACK = 0x00008000,
	GFXS0_CULL_FRONT = 0x0000C000,
	GFXS0_CULL_MASK = 0x0000C000,
	GFXS0_SRCBLEND_ALPHA_SHIFT = 16,
	GFXS0_SRCBLEND_ALPHA_MASK = 0x000F0000,
	GFXS0_DSTBLEND_ALPHA_SHIFT = 20,
	GFXS0_DSTBLEND_ALPHA_MASK = 0x00F00000,
	GFXS0_BLENDOP_ALPHA_SHIFT = 24,
	GFXS0_BLENDOP_ALPHA_MASK = 0x07000000,
	GFXS0_BLEND_ALPHA_MASK = 0x07FF0000,
	GFXS0_COLORWRITE_RGB = 0x08000000,
	GFXS0_COLORWRITE_ALPHA = 0x10000000,
	GFXS0_COLORWRITE_MASK = 0x18000000,
	GFXS0_POLYMODE_LINE = 0x80000000,
};

enum
{
	GFXS1_DEPTHWRITE = 0x00000001,
	GFXS1_DEPTHTEST_DISABLE = 0x00000002,
	GFXS1_DEPTHTEST_SHIFT = 2,
	GFXS1_DEPTHTEST_ALWAYS = 0x00000000,
	GFXS1_DEPTHTEST_LESS = 0x00000004,
	GFXS1_DEPTHTEST_EQUAL = 0x00000008,
	GFXS1_DEPTHTEST_LESSEQUAL = 0x0000000C,
	GFXS1_DEPTHTEST_MASK = 0x0000000C,
	GFXS1_DEPTHFUNC_MASK = 0x0000000F,
	GFXS1_POLYGON_OFFSET_SHIFT = 4,
	GFXS1_POLYGON_OFFSET_0 = 0x00000000,
	GFXS1_POLYGON_OFFSET_1 = 0x00000010,
	GFXS1_POLYGON_OFFSET_2 = 0x00000020,
	GFXS1_POLYGON_OFFSET_SHADOWMAP = 0x00000030,
	GFXS1_POLYGON_OFFSET_MASK = 0x00000030,
	GFXS1_STENCIL_FRONT_ENABLE = 0x00000040,
	GFXS1_STENCIL_BACK_ENABLE = 0x00000080,
	GFXS1_STENCIL_MASK = 0x000000C0,
	GFXS1_STENCIL_FRONT_PASS_SHIFT = 8,
	GFXS1_STENCIL_FRONT_FAIL_SHIFT = 11,
	GFXS1_STENCIL_FRONT_ZFAIL_SHIFT = 14,
	GFXS1_STENCIL_FRONT_FUNC_SHIFT = 17,
	GFXS1_STENCIL_FRONT_MASK = 0x000FFF00,
	GFXS1_STENCIL_BACK_PASS_SHIFT = 20,
	GFXS1_STENCIL_BACK_FAIL_SHIFT = 23,
	GFXS1_STENCIL_BACK_ZFAIL_SHIFT = 26,
	GFXS1_STENCIL_BACK_FUNC_SHIFT = 29,
	GFXS1_STENCIL_BACK_MASK = 0xFFF00000,
};

enum
{
	MTL_GAMEFLAG_FORCE_CASTS_SHADOW = 0x01,
	MTL_GAMEFLAG_LIGHTMAP = 0x02,
	MTL_GAMEFLAG_CASTS_SHADOW = 0x40,
	MTL_GAMEFLAG_WATER = 0x80,
};

enum
{
	MTL_STATE_FLAG_CULL_BACK = 0x01,
	MTL_STATE_FLAG_CULL_FRONT = 0x02,
	MTL_STATE_FLAG_DECAL = 0x04,
	MTL_STATE_FLAG_WRITES_DEPTH = 0x08,
	MTL_STATE_FLAG_USES_DEPTH_BUFFER = 0x10,
	MTL_STATE_FLAG_USES_STENCIL_BUFFER = 0x20,
	MTL_STATE_FLAG_CULL_SHADOW_BACK = 0x40,
	MTL_STATE_FLAG_CULL_SHADOW_FRONT = 0x80,
};

enum
{
	MTL_SORT_PRIMARY_SORT_KEY_BITS = 6,
	MTL_LAYER_LIMIT = 5,
	R_MAX_PIXEL_SHADER_CONSTS = 256,
	SAMPLER_INDEX_INVALID = 255,
	CUSTOM_SAMPLER_COUNT = 3,
};

enum MaterialStateSet
{
	MTL_STATE_SET_ALPHA_TEST = 0,
	MTL_STATE_SET_BLEND_FUNC_RGB = 1,
	MTL_STATE_SET_BLEND_FUNC_ALPHA = 2,
	MTL_STATE_SET_CULL_FACE = 3,
	MTL_STATE_SET_DEPTH_TEST = 4,
	MTL_STATE_SET_DEPTH_WRITE = 5,
	MTL_STATE_SET_COLOR_WRITE = 6,
	MTL_STATE_SET_POLYGON_OFFSET = 7,
	MTL_STATE_SET_STENCIL = 8,
	MTL_STATE_SET_WIREFRAME = 9,
	MTL_STATE_SET_COUNT = 10,
};

enum MtlParseSuccess
{
	MTL_PARSE_SUCCESS = 0,
	MTL_PARSE_NO_MATCH = 1,
	MTL_PARSE_ERROR = 2,
};

enum ShaderParamType
{
	SHADER_PARAM_FLOAT4 = 0,
	SHADER_PARAM_SAMPLER_2D = 1,
	SHADER_PARAM_SAMPLER_3D = 2,
	SHADER_PARAM_SAMPLER_CUBE = 3,
};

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
	IDirect3DVertexDeclaration9 *decl[VERTDECL_COUNT];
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

struct MaterialInfoRaw
{
	unsigned int nameOffset;
	unsigned int refImageNameOffset;
	unsigned char gameFlags;
	unsigned char sortKey;
	unsigned char textureAtlasRowCount;
	unsigned char textureAtlasColumnCount;
	float maxDeformMove;
	unsigned char deformFlags;
	unsigned char usage;
	unsigned short toolFlags;
	unsigned int locale;
	unsigned short autoTexScaleWidth;
	unsigned short autoTexScaleHeight;
	float tessSize;
	int surfaceFlags;
	int contents;
};

struct MaterialRaw
{
	MaterialInfoRaw info;
	unsigned int refStateBits[2];
	unsigned short textureCount;
	unsigned short constantCount;
	unsigned int techSetNameOffset;
	unsigned int textureTableOffset;
	unsigned int constantTableOffset;
};

struct MaterialTextureDefRaw
{
	unsigned int nameOffset;
	unsigned char samplerState;
	unsigned char semantic;
	union
	{
		unsigned int imageNameOffset;
		unsigned int waterDefOffset;
	} u;
};

struct MaterialConstantDefRaw
{
	unsigned int nameOffset;
	float literal[4];
};

struct MaterialWaterDef
{
	unsigned short textureWidth;
	float horizontalWorldLength;
	float verticalWorldLength;
	float amplitude;
	float windSpeed;
	float windDirection[2];
	unsigned int mapNameOffset;
};

struct WaterWritable
{
	float floatTime;
};

struct complex_s
{
	float real;
	float imag;
};

struct water_t
{
	WaterWritable writable;
	complex_s *H0;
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

struct MaterialStateMapRule
{
	unsigned int stateBitsMask[2];
	unsigned int stateBitsValue[2];
	unsigned int stateBitsSet[2];
	unsigned int stateBitsClear[2];
};

struct MaterialStateMapRuleSet
{
	int ruleCount;
	MaterialStateMapRule rules[1];
};

struct MaterialStateMap
{
	const char *name;
	MaterialStateMapRuleSet *ruleSet[MTL_STATE_SET_COUNT];
};

struct MtlStateMapBitName
{
	const char *name;
	unsigned int bits;
};

struct MtlStateMapBitGroup
{
	const char *name;
	const MtlStateMapBitName *bitNames;
	unsigned int stateBitsMask[2];
};

struct CodeSamplerSource
{
	const char *name;
	MaterialTextureSource source;
	const CodeSamplerSource *subtable;
	int arrayCount;
	int arrayStride;
};

struct CodeConstantSource
{
	const char *name;
	unsigned char source;
	const CodeConstantSource *subtable;
	int arrayCount;
	int arrayStride;
};

struct ShaderIndexRange
{
	unsigned int first;
	unsigned int count;
	bool isImplicit;
};

struct ShaderArgumentDest
{
	ShaderIndexRange indexRange;
	const char *paramName;
};

struct ShaderArgumentSource
{
	ShaderIndexRange indexRange;
	unsigned short type;
	union
	{
		const float *literalConst;
		unsigned short codeIndex;
		const char *name;
	} u;
};

struct ShaderUniformDef
{
	ShaderParamType type;
	const char *name;
	unsigned short index;
	unsigned short resourceDest;
	bool isTransposed;
	bool isAssigned;
};

struct ShaderVaryingDef
{
	const char *name;
	unsigned char streamDest;
	unsigned char resourceDest;
	bool isAssigned;
};

struct ShaderParameterSet
{
	ShaderUniformDef uniformInputs[512];
	ShaderVaryingDef varyingInputs[512];
	ShaderVaryingDef outputs[16];
	unsigned int uniformInputCount;
	unsigned int varyingInputCount;
	unsigned int outputCount;
};

struct MaterialString
{
	const char *string;
	unsigned int hash;
};

struct MaterialTypeInfo
{
	const char *prefix;
	const char *techniqueSetPrefix;
	unsigned int prefixLen;
};

struct LayeredTechniqueSetName
{
	const char *baseName;
	const char *smPrefix;
	const char *hsmPrefix;
	const char *layerSuffix;
};

struct CachedShaderText
{
	const char *name;
	const char *text;
	unsigned int len;
};

/* External engine / linker helpers */
void *Material_Alloc( int size );
void Material_Free( Material *mtl );
const char *R_ErrorDescription( HRESULT hr );
bool Material_IsStub( const Material *mtl );
MaterialTechniqueSet *Material_RegisterTechniqueSet( const char *name );
int Material_OpenFile( const char *name, int *file );
struct GfxSurface;
struct GfxWorldVertex;

unsigned int Com_GetBspVersion( void );
Material *R_GetBspMaterial( unsigned int materialIndex, GfxSurface *surface, GfxWorldVertex *vertsMem );
water_t *R_LoadWaterSetup( const water_t *water );
int R_ComparePixelConsts( const Material *const mtl[2], const MaterialPass *const pass[2] );
bool Material_IsMatureContent( unsigned char semantic, const char *imageName );
Material *Material_Load( const char *assetName, int imageTrack );
MaterialTechniqueSet *Material_LoadTechniqueSet( const char *name, int renderer );

/* Inline helpers from r_material.h */
inline Material *Material_FromHandle( Material *handle )
{
	assert( handle );
	assert( handle->info.name );
	assert( handle->info.name[0] );
	return handle;
}

inline MaterialTechniqueSet *Material_GetTechniqueSet( const Material *material )
{
	assert( material );
	assertWithString( material->techniqueSet, material->info.name );
	return material->techniqueSet;
}

inline MaterialTechnique *Material_GetTechnique( const Material *material, unsigned int techType )
{
	MaterialTechniqueSet *techSet = Material_GetTechniqueSet( material );
	assert( techSet );
	return techSet->techniques[techType];
}

inline bool Material_WritesDepth( const Material *material )
{
	return (material->stateFlags & MTL_STATE_FLAG_WRITES_DEPTH) != 0;
}

inline bool Material_HasTechnique( const Material *material, unsigned int techType )
{
	return Material_GetTechnique( material, techType ) != NULL;
}

inline bool Material_IsDecal( const Material *material )
{
	return (material->stateFlags & MTL_STATE_FLAG_DECAL) != 0;
}

/* Inline helper from r_drawsurf.h */
inline unsigned int R_DrawSurfPrimarySortKey( const Material *material )
{
	bcassert( material->info.sortKey, 1 << MTL_SORT_PRIMARY_SORT_KEY_BITS );
	return material->info.sortKey;
}

void Material_FreeAll( void );
void Material_Sort( void );
void Material_PreLoadAllShaderText( void );
void Material_GetInfo( Material *handle, MaterialInfo *matInfo );
void Material_BeginTechsetInfo( const char *name );
void Material_DumpTechsetInfo( void );
void Material_RecordTechset( const char *name );
const char *Material_GetName( Material *handle );
void Material_Init( void );
void Material_Shutdown( void );
Material *Material_RegisterHandle( const char *name, int imageTrack );

#endif
