/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef DB_ASSETTYPES_H
#define DB_ASSETTYPES_H

#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_pack_types.h"
#include "../gfx_d3d/r_image.h"
#include "../gfx_d3d/r_font.h"
#include "../gfx_d3d/r_sky.h"
#include "../physics/physconstraints_db.h"
#include "../xanim/xanim_public.h"
#include "../xanim/xmodel.h"
#include "../gfx_d3d/r_xsurface.h"
#include "../qcommon/qfiles.h"
#include "../qcommon/com_bsp_api.h"
#include "../qcommon/cm_clipmap.h"
#include "../ui/ui_expressions.h"
#include "../ui/ui_shared.h"
#include "../game/pathnode.h"
#include "../EffectsCore/fx_shared.h"

struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct IDirect3DVertexDeclaration9;
struct XModelPiece;
struct DestructiblePiece;
struct XAnimNotifyInfo;
struct XAnimDeltaPart;
struct MaterialTechnique;
struct MaterialTextureDef;
struct MaterialConstantDef;
struct GfxStateBits;
struct snd_alias_t;
struct FxImpactEntry;
struct GfxWorldVertex;
struct GfxLight;
struct GfxReflectionProbe;
struct GfxCorona;
struct GfxCell;
struct GfxLightmapArray;
struct GfxBrushModel;
struct MaterialMemory;
struct GfxSceneDynModel;
struct GfxSceneDynBrush;
struct GfxShadowGeometry;
struct GfxLightRegion;
struct GfxStaticModelInst;
struct GfxSurface;
struct GfxCullGroup;
struct GfxStaticModelDrawInst;
struct GfxLightGridEntry;
struct GfxLightGridColors;
struct GfxWorldLodChain;
struct GfxWorldLodInfo;
struct PackIndexEntry;
struct flameTable;

#include "db_assettype.h"

struct XSurfaceCollisionAabb
{
	unsigned short mins[3];
	unsigned short maxs[3];
};

struct XSurfaceCollisionNode
{
	XSurfaceCollisionAabb aabb;
	unsigned short childBeginIndex;
	unsigned short childCount;
};

struct XSurfaceCollisionLeaf
{
	unsigned short triangleBeginIndex;
};

struct XSurfaceCollisionTree
{
	float trans[3];
	float scale[3];
	unsigned int nodeCount;
	XSurfaceCollisionNode *nodes;
	unsigned int leafCount;
	XSurfaceCollisionLeaf *leafs;
};

#include "../xanim/xmodel_pieces.h"

#include "../physics/destructibledef.h"

#include "../xanim/xmodel_phys.h"

struct GfxWorldVertex
{
	float xyz[3];
	float binormalSign;
	XVertexColor color;
	float texCoord[2];
	float lmapCoord[2];
	PackedUnitVec normal;
	PackedUnitVec tangent;
};

#include "../DynEntity/DynEntity_types.h"

struct GfxScaledPlacement
{
	float origin[3];
	float axis[3][3];
	float scale;
};

#include "../xanim/xanim_local.h"

#include "../gfx_d3d/r_material.h"

#include "../universal/com_sndalias_types.h"

#include "../snd_db_types.h"

struct GameWorldMp
{
	const char *name;
	PathData path;
};

struct MapEnts
{
	const char *name;
	char *entityString;
	int numEntityChars;
};

struct GfxLightImage
{
	GfxImage *image;
	unsigned char samplerState;
};

struct GfxLightDef
{
	const char *name;
	GfxLightImage attenuation;
	int lmapLookupStart;
};

struct GfxLight
{
	unsigned char type;
	unsigned char canUseShadowMap;
	short lightFlags;
	float color[3];
	float dir[3];
	float origin[3];
	float radius;
	float cosHalfFovOuter;
	float cosHalfFovInner;
	int exponent;
	unsigned int spotShadowIndex;
	GfxLightDef *def;
};

struct LocalizeEntry
{
	const char *value;
	const char *name;
};

struct FxImpactEntry
{
	FxEffectDef *nonflesh[31];
	FxEffectDef *flesh[4];
};

struct FxImpactTable
{
	const char *name;
	FxImpactEntry *table;
};

struct RawFile
{
	const char *name;
	int len;
	const char *buffer;
};

#include "../universal/com_stringtable.h"

enum
{
	SCENE_VIEW_CAMERA = 0,
	SCENE_VIEW_SUNSHADOW_0 = 1,
	SCENE_VIEW_SUNSHADOW_1 = 2,
};

enum
{
	DYNENT_COLL_CLIENT_MODEL = 0,
	DYNENT_COLL_CLIENT_BRUSH = 1,
	DYNENT_COLL_SERVER_MODEL = 2,
	DYNENT_COLL_SERVER_BRUSH = 3,
};

enum
{
	WEAP_ACCURACY_AI_VS_AI = 0,
	WEAP_ACCURACY_AI_VS_PLAYER = 1,
};

typedef unsigned short StaticModelIndex;
typedef unsigned short LeafBrush;
typedef short short3[3];
typedef IDirect3DVertexBuffer9 *GfxVertexBuffer;

struct GfxBrushModelWritable
{
	float mins[3];
	float maxs[3];
};

struct GfxBrushModel
{
	GfxBrushModelWritable writable;
	float bounds[2][3];
	unsigned int surfaceCount;
	unsigned int startSurfIndex;
};

struct srfTriangles_t
{
	int vertexLayerData;
	int firstVertex;
	unsigned short vertexCount;
	unsigned short triCount;
	int baseIndex;
	int minsIndex;
};

struct GfxSurface
{
	srfTriangles_t tris;
	Material *material;
	unsigned char lightmapIndex;
	unsigned char reflectionProbeIndex;
	unsigned char primaryLightIndex;
	unsigned char flags;
	float bounds[2][3];
};

union GfxColor
{
	unsigned int packed;
	unsigned char array[4];
};

struct GfxStaticModelInst
{
	float mins[3];
	float maxs[3];
	GfxColor groundLighting;
};

struct GfxStaticModelDrawInst
{
	float cullDist;
	GfxScaledPlacement placement;
	XModel *model;
	unsigned short smodelCacheIndex[4];
	unsigned short lightingHandle;
	unsigned char reflectionProbeIndex;
	unsigned char primaryLightIndex;
	unsigned char flags;
	float lightingOrigin[3];
	unsigned int extraFlags;
};

struct GfxAabbTree
{
	float mins[3];
	float maxs[3];
	unsigned short childCount;
	unsigned short surfaceCount;
	unsigned short startSurfIndex;
	unsigned short smodelIndexCount;
	unsigned short *smodelIndexes;
	int childrenOffset;
};

struct DpvsPlane
{
	float coeffs[4];
	unsigned char side[3];
	unsigned char flags;
};

struct GfxPortal;

struct GfxPortalWritable
{
	bool isQueued;
	bool isAncestor;
	unsigned char recursionDepth;
	unsigned char hullPointCount;
	float (*hullPoints)[2];
	GfxPortal *queuedParent;
};

struct GfxPortal
{
	GfxPortalWritable writable;
	DpvsPlane plane;
	GfxCell *cell;
	float (*vertices)[3];
	unsigned char vertexCount;
	float hullAxis[2][3];
};

struct GfxCell
{
	float mins[3];
	float maxs[3];
	int aabbTreeCount;
	GfxAabbTree *aabbTree;
	int portalCount;
	GfxPortal *portals;
	int cullGroupCount;
	int *cullGroups;
	unsigned char reflectionProbeCount;
	unsigned char *reflectionProbes;
};

struct GfxCullGroup
{
	float mins[3];
	float maxs[3];
	int surfaceCount;
	int startSurfIndex;
};

struct GfxReflectionProbe
{
	float origin[3];
	GfxImage *reflectionImage;
};

struct GfxCorona
{
	float origin[3];
	float size;
	float color[3];
	float intensity;
};

struct GfxLightmapArray
{
	GfxImage *primary;
	GfxImage *secondary;
};

struct GfxShadowGeometry
{
	unsigned short surfaceCount;
	unsigned short smodelCount;
	unsigned short *sortedSurfIndex;
	unsigned short *smodelIndex;
};

#include "../gfx_d3d/r_lightgrid.h"

struct MaterialMemory
{
	Material *material;
	int memory;
};

struct GfxSceneDynModel
{
	unsigned short info[2];
	unsigned short dynEntId;
};

struct GfxSceneDynBrush
{
	unsigned short info;
	unsigned short dynEntId;
};

struct GfxWorldLodChain
{
	float origin[3];
	float lastDist;
	unsigned int firstLodInfo;
	unsigned short lodInfoCount;
};

struct GfxWorldLodInfo
{
	float dist;
	unsigned int firstSurf;
	unsigned short surfCount;
};

struct GfxWorldStreamInfo
{
	int aabbTreeCount;
};

struct GfxWorldVertexData
{
	GfxWorldVertex *vertices;
	IDirect3DVertexBuffer9 *worldVb;
};

struct GfxWorldVertexLayerData
{
	unsigned char *data;
	IDirect3DVertexBuffer9 *layerVb;
};

struct SunLightParseParams
{
	char name[64];
	float ambientScale;
	float ambientColor[3];
	float diffuseFraction;
	float sunLight;
	float sunColor[3];
	float diffuseColor[3];
	unsigned char diffuseColorHasBeenSet;
	float angles[3];
	float treeScatterIntensity;
	float treeScatterAmount;
};

struct GfxWorldDpvsPlanes
{
	int cellCount;
	cplane_t *planes;
	unsigned short *nodes;
	unsigned int *sceneEntCellBits;
};

struct GfxWorldDpvsStatic
{
	unsigned int smodelCount;
	unsigned int staticSurfaceCount;
	unsigned int litSurfsBegin;
	unsigned int litSurfsEnd;
	unsigned int decalSurfsBegin;
	unsigned int decalSurfsEnd;
	unsigned int emissiveSurfsBegin;
	unsigned int emissiveSurfsEnd;
	unsigned int smodelVisDataCount;
	unsigned int surfaceVisDataCount;
	unsigned char *smodelVisData[3];
	unsigned char *surfaceVisData[3];
	unsigned int *lodData;
	unsigned short *sortedSurfIndex;
	GfxStaticModelInst *smodelInsts;
	GfxSurface *surfaces;
	GfxCullGroup *cullGroups;
	GfxStaticModelDrawInst *smodelDrawInsts;
	GfxDrawSurf *surfaceMaterials;
	unsigned int *surfaceCastsSunShadow;
	int usageCount;
};

struct GfxWorldDpvsDynamic
{
	unsigned int dynEntClientWordCount[2];
	unsigned int dynEntClientCount[2];
	unsigned int *dynEntCellBits[2];
	unsigned char *dynEntVisData[2][3];
};

struct GfxWaterBuffer
{
	unsigned int bufferSize;
	vec4_t *buffer;
};

struct GfxWorld
{
	const char *name;
	const char *baseName;
	int planeCount;
	int nodeCount;
	int indexCount;
	unsigned short *indices;
	int surfaceCount;
	GfxWorldStreamInfo streamInfo;
	int skySurfCount;
	int *skyStartSurfs;
	GfxImage *skyImage;
	unsigned char skySamplerState;
	const char *skyBoxModel;
	unsigned int vertexCount;
	GfxWorldVertexData vd;
	unsigned int vertexLayerDataSize;
	GfxWorldVertexLayerData vld;
	unsigned int vertexLayerDataCount;
	SunLightParseParams sunParse;
	GfxLight *sunLight;
	float sunColorFromBsp[3];
	unsigned int sunPrimaryLightIndex;
	unsigned int primaryLightCount;
	int cullGroupCount;
	unsigned int reflectionProbeCount;
	GfxReflectionProbe *reflectionProbes;
	GfxTexture *reflectionProbeTextures;
	unsigned int coronaCount;
	GfxCorona *coronas;
	GfxWorldDpvsPlanes dpvsPlanes;
	int cellBitsCount;
	GfxCell *cells;
	int lightmapCount;
	GfxLightmapArray *lightmaps;
	GfxLightGrid lightGrid;
	GfxTexture *lightmapPrimaryTextures;
	GfxTexture *lightmapSecondaryTextures;
	int modelCount;
	GfxBrushModel *models;
	float mins[3];
	float maxs[3];
	unsigned int checksum;
	int materialMemoryCount;
	MaterialMemory *materialMemory;
	sunflare_t sun;
	float outdoorLookupMatrix[4][4];
	GfxImage *outdoorImage;
	unsigned int *cellCasterBits;
	GfxSceneDynModel *sceneDynModel;
	GfxSceneDynBrush *sceneDynBrush;
	unsigned int *primaryLightEntityShadowVis;
	unsigned int *primaryLightDynEntShadowVis[2];
	unsigned char *nonSunPrimaryLightForModelDynEnt;
	GfxShadowGeometry *shadowGeom;
	GfxLightRegion *lightRegion;
	GfxWorldDpvsStatic dpvs;
	GfxWorldDpvsDynamic dpvsDyn;
	unsigned int worldLodChainCount;
	GfxWorldLodChain *worldLodChains;
	unsigned int worldLodInfoCount;
	GfxWorldLodInfo *worldLodInfos;
	unsigned int worldLodSurfaceCount;
	unsigned int *worldLodSurfaces;
	float waterDirection;
	GfxWaterBuffer waterBuffers[2];
	Material *waterMaterial;
};

struct CollisionBorder
{
	float distEq[3];
	float zBase;
	float zSlope;
	float start;
	float length;
};

struct CollisionPartition
{
	unsigned char triCount;
	unsigned char borderCount;
	int firstTri;
	int firstVertSegment;
	int firstTriSegment;
	CollisionBorder *borders;
};

struct __declspec(align(16)) cbrush_t
{
	float mins[3];
	int contents;
	float maxs[3];
	unsigned int numsides;
	cbrushside_t *sides;
	short axialMaterialNum[2][3];
	unsigned char *baseAdjacentSide;
	short firstAdjacentSideOffsets[2][3];
	unsigned char edgeCount[2][3];
	unsigned int numverts;
	vec3_t *verts;
};

#include "db_weapontypes.h"
#include "db_assetlist.h"

#endif
