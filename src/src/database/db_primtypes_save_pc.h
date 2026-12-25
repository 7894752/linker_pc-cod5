/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef DB_PRIMTYPES_SAVE_PC_H
#define DB_PRIMTYPES_SAVE_PC_H
#include <string.h>
#include "../universal/assertive.h"
#include "db_file.h"
#include "db_stream.h"
#include "db_assettypes.h"
void Save_Stream( bool atStreamStart, const void *ptr, int size, void **outPtr );
void Mark_Stream( bool atStreamStart, const void *ptr, int size );
unsigned int DB_ConvertPointerToAlias( const void *data, unsigned int *out );
unsigned int DB_FindStreamData( const void *data );
void DB_AddStreamData( const void *data, unsigned int offset );
void DB_AddStreamPointer( const void *data, const void *ptr );
void DB_PushAssetSize( int type, void *header );
void DB_PopAssetSize();
unsigned char *DB_GetSourcePos();
void DB_ReuseXString( const char **var );
void DB_AddXString( const char *var );
void Save_ScriptStringCustom( unsigned short *var, unsigned short *out );
void Mark_ScriptStringCustom( unsigned short *var );
typedef snd_alias_list_t *snd_alias_list_name;
void Save_snd_alias_list_nameCustom( snd_alias_list_name *var, snd_alias_list_name *out );
void Mark_snd_alias_list_nameCustom( snd_alias_list_name *var );
void Save_GfxTextureLoadCustom( GfxImageLoadDef **var, GfxImage *image );
void Save_intEndian( int *var, int *out );
void Save_unsignedEndian( unsigned int *var, unsigned int *out );
void Save_uintEndian( unsigned int *var, unsigned int *out );
void Save_uint32_tEndian( unsigned int *var, unsigned int *out );
void Save_DWORDEndian( unsigned int *var, unsigned int *out );
void Save_floatEndian( float *var, float *out );
void Save_shortEndian( short *var, short *out );
void Save_int16_tEndian( short *var, short *out );
void Save_uint16_tEndian( unsigned short *var, unsigned short *out );
void Save_ushortEndian( unsigned short *var, unsigned short *out );
void Save_UnsignedShortEndian( unsigned short *var, unsigned short *out );
void Save_DynEntityIdEndian( unsigned short *var, unsigned short *out );
void Save_MapTypeEndian( MapType *var, MapType *out );
void Save_nodeTypeEndian( nodeType *var, nodeType *out );
void Save_ConstraintTypeEndian( ConstraintType *var, ConstraintType *out );
void Save_AttachPointTypeEndian( AttachPointType *var, AttachPointType *out );
void Save_snd_category_tEndian( int *var, int *out );
void Save_snd_limit_type_tEndian( SndCurveType *var, SndCurveType *out );
void Save_snd_randomize_type_tEndian( SndPanType *var, SndPanType *out );
typedef unsigned char byte;
typedef unsigned int uint;
typedef unsigned int uint32_t;
typedef unsigned short ushort;
typedef unsigned short UnsignedShort;
typedef unsigned short ScriptString;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef short XQuat2[2];
typedef short XQuat[4];
typedef float vec_t;
typedef float vec2_t[2];
typedef float vec3_t[3];
typedef float shared_vec3_t[3];
typedef float vec4_t[4];
typedef int XPartBits[4];
typedef short Short3[3];
typedef unsigned char ByteVec[3];
typedef unsigned short UShortVec[3];
typedef const char ConstChar;
typedef const char *TempString;
typedef const char *XString;
typedef int qboolean;
typedef GfxTexture GfxTextureLoad;
typedef cplane_s cplane_t;
typedef unsigned char cbrushedge_t;
typedef unsigned short XBlendInfo;
typedef unsigned short r_index16_t;
typedef GfxWorldVertex GfxWorldVertex0;
typedef GfxPackedVertex GfxPackedVertex0;
typedef XModelCollTri_s XModelCollTri;
typedef XModelCollSurf_s XModelCollSurf;
typedef Font_s Font;
typedef int FxElemDefFlags;
typedef statement_s statement;
typedef itemDef_s itemDef_t;
typedef windowDef_t Window;
typedef rectDef_s UiRectangle;
typedef ItemKeyHandler ItemKeyHandlerNext;
void *varvoid;
void *streamvoid;
void *outvoid;
bool *varbool;
bool *streambool;
bool *outbool;
unsigned char *varBYTE;
unsigned char *streamBYTE;
unsigned char *outBYTE;
signed char *varint8_t;
signed char *streamint8_t;
signed char *outint8_t;
int *varint32_t;
int *streamint32_t;
int *outint32_t;
unsigned char *varuint8_t;
unsigned char *streamuint8_t;
unsigned char *outuint8_t;
unsigned __int64 *varuint64_t;
unsigned __int64 *streamuint64_t;
unsigned __int64 *outuint64_t;
unsigned char *varbyte4;
unsigned char *streambyte4;
unsigned char *outbyte4;
unsigned char *varbyte16;
unsigned char *streambyte16;
unsigned char *outbyte16;
unsigned char *varbyte32;
unsigned char *streambyte32;
unsigned char *outbyte32;
unsigned char *varbyte128;
unsigned char *streambyte128;
unsigned char *outbyte128;
unsigned char *varbyte4096;
unsigned char *streambyte4096;
unsigned char *outbyte4096;
unsigned int *varraw_DWORD;
unsigned int *streamraw_DWORD;
unsigned int *outraw_DWORD;
float *varraw_float;
float *streamraw_float;
float *outraw_float;
unsigned short *varraw_ushort;
unsigned short *streamraw_ushort;
unsigned short *outraw_ushort;
extern XAssetList *varXAssetList;
extern XAssetList *streamXAssetList;
extern XAsset *varXAsset;
extern PhysConstraints * *varPhysConstraintsPtr;
extern DestructibleDef * *varDestructibleDefPtr;
vec4_t *varraw_vec4_t;
vec4_t *streamraw_vec4_t;
vec4_t *outraw_vec4_t;
typedef unsigned char raw_byte;
typedef unsigned char raw_byte16;
typedef unsigned int raw_uint;
typedef unsigned int raw_uint128;
XQuat *varXQuat;
XQuat *streamXQuat;
XQuat *outXQuat;
char *varchar;
char *streamchar;
char *outchar;
byte *varbyte;
byte *streambyte;
byte *outbyte;
ConstChar *varConstChar;
ConstChar *streamConstChar;
ConstChar *outConstChar;
int *varint;
int *streamint;
int *outint;
qboolean *varqboolean;
qboolean *streamqboolean;
qboolean *outqboolean;
unsigned int *varunsigned;
unsigned int *streamunsigned;
unsigned int *outunsigned;
unsigned int *varDWORD;
unsigned int *streamDWORD;
unsigned int *outDWORD;
uint *varuint;
uint *streamuint;
uint *outuint;
PackedUnitVec *varPackedUnitVec;
PackedUnitVec *streamPackedUnitVec;
PackedUnitVec *outPackedUnitVec;
uint32_t *varuint32_t;
uint32_t *streamuint32_t;
uint32_t *outuint32_t;
unsigned char *varraw_byte;
unsigned char *streamraw_byte;
unsigned char *outraw_byte;
unsigned char *varraw_byte16;
unsigned char *streamraw_byte16;
unsigned char *outraw_byte16;
unsigned int *varraw_uint;
unsigned int *streamraw_uint;
unsigned int *outraw_uint;
unsigned int *varraw_uint128;
unsigned int *streamraw_uint128;
unsigned int *outraw_uint128;
GfxScaledPlacement *varGfxScaledPlacement;
GfxScaledPlacement *streamGfxScaledPlacement;
GfxScaledPlacement *outGfxScaledPlacement;
extern GfxBrushModel *varGfxBrushModel;
extern GfxBrushModel *streamGfxBrushModel;
extern GfxBrushModel *outGfxBrushModel;
float *varfloat;
float *streamfloat;
float *outfloat;
vec_t *varvec_t;
vec_t *streamvec_t;
vec_t *outvec_t;
vec2_t *varvec2_t;
vec2_t *streamvec2_t;
vec2_t *outvec2_t;
vec3_t *varvec3_t;
vec3_t *streamvec3_t;
vec3_t *outvec3_t;
vec4_t *varvec4_t;
vec4_t *streamvec4_t;
vec4_t *outvec4_t;
shared_vec3_t *varshared_vec3_t;
shared_vec3_t *streamshared_vec3_t;
shared_vec3_t *outshared_vec3_t;
short *varshort;
short *streamshort;
short *outshort;
int16_t *varint16_t;
int16_t *streamint16_t;
int16_t *outint16_t;
ushort *varushort;
ushort *streamushort;
ushort *outushort;
XQuat2 *varXQuat2;
XQuat2 *streamXQuat2;
XQuat2 *outXQuat2;
UnsignedShort *varUnsignedShort;
UnsignedShort *streamUnsignedShort;
UnsignedShort *outUnsignedShort;
extern uint16_t *varuint16_t;
ByteVec *varByteVec;
ByteVec *streamByteVec;
ByteVec *outByteVec;
UShortVec *varUShortVec;
UShortVec *streamUShortVec;
UShortVec *outUShortVec;
ScriptString *varScriptString;
ScriptString *streamScriptString;
ScriptString *outScriptString;
TempString *varTempString;
TempString *streamTempString;
TempString *outTempString;
XString *varXString;
XString *streamXString;
XString *outXString;
XString * *varXStringPtr;
XString * *streamXStringPtr;
XString * *outXStringPtr;
ScriptStringList *varScriptStringList;
ScriptStringList *streamScriptStringList;
ScriptStringList *outScriptStringList;
complex_t *varcomplex_t;
complex_t *streamcomplex_t;
complex_t *outcomplex_t;
dmaterial_t *vardmaterial_t;
dmaterial_t *streamdmaterial_t;
dmaterial_t *outdmaterial_t;

extern PhysConstraints *varPhysConstraints;
extern GfxBrushModel *outGfxBrushModel;
extern GfxScaledPlacement *outGfxPackedPlacement;
extern GfxPackedVertex *outGfxPackedVertex;
extern GfxPackedVertex0 *outGfxPackedVertex0;
extern GfxPlacement *outGfxPlacement;
extern GfxWorldVertex *outGfxWorldVertex;
extern GfxWorldVertex0 *outGfxWorldVertex0;
extern MaterialInfo *outMaterialInfo;
extern PackedTexCoords *outPackedTexCoords;
extern uint16_t *outuint16_t;
extern GfxBrushModel *streamGfxBrushModel;
extern GfxScaledPlacement *streamGfxPackedPlacement;
extern GfxPackedVertex *streamGfxPackedVertex;
extern GfxPackedVertex0 *streamGfxPackedVertex0;
extern GfxPlacement *streamGfxPlacement;
extern GfxWorldVertex *streamGfxWorldVertex;
extern GfxWorldVertex0 *streamGfxWorldVertex0;
extern MaterialInfo *streamMaterialInfo;
extern PackedTexCoords *streamPackedTexCoords;
extern uint16_t *streamuint16_t;
extern GfxBrushModel *varGfxBrushModel;
extern GfxScaledPlacement *varGfxPackedPlacement;
extern GfxPackedVertex *varGfxPackedVertex;
extern GfxPackedVertex0 *varGfxPackedVertex0;
extern GfxPlacement *varGfxPlacement;
extern GfxWorldVertex *varGfxWorldVertex;
extern GfxWorldVertex0 *varGfxWorldVertex0;
extern MaterialInfo *varMaterialInfo;
extern PackedTexCoords *varPackedTexCoords;
extern uint16_t *varuint16_t;

void Save_charArray( bool atStreamStart, int count );
void Save_byteArray( bool atStreamStart, int count );
void Save_ConstCharArray( bool atStreamStart, int count );
void Save_intArray( bool atStreamStart, int count );
void Save_qboolean( bool atStreamStart );
void Save_unsignedArray( bool atStreamStart, int count );
void Save_DWORDArray( bool atStreamStart, int count );
void Save_uint( bool atStreamStart );
void Save_uintArray( bool atStreamStart, int count );
void Save_uint32_tArray( bool atStreamStart, int count );
void Save_floatArray( bool atStreamStart, int count );
void Save_vec_t( bool atStreamStart );
void Save_vec2_tArray( bool atStreamStart, int count );
void Save_vec3_t( bool atStreamStart );
void Save_vec3_tArray( bool atStreamStart, int count );
void Save_vec4_tArray( bool atStreamStart, int count );
void Save_shared_vec3_tArray( bool atStreamStart, int count );
void Mark_shared_vec3_tArray( bool atStreamStart, int count );
void Save_shortArray( bool atStreamStart, int count );
void Save_int16_tArray( bool atStreamStart, int count );
void Save_ushortArray( bool atStreamStart, int count );
void Save_XQuat2( bool atStreamStart );
void Save_XQuat2Array( bool atStreamStart, int count );
void Save_UnsignedShortArray( bool atStreamStart, int count );
void Save_ByteVecArray( bool atStreamStart, int count );
void Save_ScriptStringArray( bool atStreamStart, int count );
void Mark_ScriptStringArray( bool atStreamStart, int count );
void Save_TempString( bool atStreamStart );
void Save_TempStringArray( bool atStreamStart, int count );
void Mark_TempString( bool atStreamStart );
void Mark_TempStringArray( bool atStreamStart, int count );
void Save_XString( bool atStreamStart );
void Save_XStringArray( bool atStreamStart, int count );
void Mark_XString( bool atStreamStart );
void Mark_XStringArray( bool atStreamStart, int count );
void Save_XStringPtr( bool atStreamStart );
void Mark_XStringPtr( bool atStreamStart );
void Save_ScriptStringList( bool atStreamStart );
void Save_complex_t( bool atStreamStart );
void Save_complex_tArray( bool atStreamStart, int count );
void Save_dmaterial_t( bool atStreamStart );
void Save_dmaterial_tArray( bool atStreamStart, int count );
void Save_MaterialInfo( bool atStreamStart );
void Save_uint16_tArray( bool atStreamStart, int count );
void Save_PackedTexCoords( bool atStreamStart );
void Save_GfxWorldVertex( bool atStreamStart );
void Save_GfxWorldVertex0Array( bool atStreamStart, int count );
void Save_GfxPackedVertex( bool atStreamStart );
void Save_GfxPackedVertex0Array( bool atStreamStart, int count );
void Save_GfxPlacement( bool atStreamStart );
void Save_GfxPackedPlacement( bool atStreamStart );
void Save_GfxBrushModel( bool atStreamStart );
void Save_GfxBrushModelArray( bool atStreamStart, int count );
void Save_UShortVecArray( bool atStreamStart, int count );
void Save_XAnimIndices( bool atStreamStart );
void Mark_XAnimIndices( bool atStreamStart );
void Save_XAnimDynamicIndicesDeltaQuat( bool atStreamStart );
void Mark_XAnimDynamicIndicesDeltaQuat( bool atStreamStart );
void Save_XAnimDeltaPartQuatDataFrames( bool atStreamStart );
void Mark_XAnimDeltaPartQuatDataFrames( bool atStreamStart );
void Save_XAnimDeltaPartQuatData( bool atStreamStart );
void Save_XAnimDeltaPartQuat( bool atStreamStart );
void Mark_XAnimDeltaPartQuat( bool atStreamStart );
void Save_XAnimDynamicIndicesTrans( bool atStreamStart );
void Mark_XAnimDynamicIndicesTrans( bool atStreamStart );
void Save_XAnimDynamicFrames( bool atStreamStart );
void Mark_XAnimDynamicFrames( bool atStreamStart );
void Save_XAnimPartTransFrames( bool atStreamStart );
void Mark_XAnimPartTransFrames( bool atStreamStart );
void Save_XAnimPartTransData( bool atStreamStart );
void Save_XAnimPartTrans( bool atStreamStart );
void Mark_XAnimPartTrans( bool atStreamStart );
void Save_XAnimDeltaPart( bool atStreamStart );
void Mark_XAnimDeltaPart( bool atStreamStart );
void Save_XAnimNotifyInfo( bool atStreamStart );
void Save_XAnimNotifyInfoArray( bool atStreamStart, int count );
void Mark_XAnimNotifyInfoArray( bool atStreamStart, int count );
void Save_XAnimParts( bool atStreamStart );
void Mark_XAnimParts( bool atStreamStart );
void Save_XAnimPartsPtr( bool atStreamStart );
void Mark_XAnimPartsPtr( bool atStreamStart );
void Save_PhysPreset( bool atStreamStart );
void Mark_PhysPreset( bool atStreamStart );
void Save_PhysPresetPtr( bool atStreamStart );
void Mark_PhysPresetPtr( bool atStreamStart );
void Save_PhysMass( bool atStreamStart );
void Save_MapTypeArray( bool atStreamStart, int count );
void Save_GfxImageLoadDef( bool atStreamStart );
void Mark_GfxImageLoadDef( bool atStreamStart );
void Save_GfxTextureLoad( bool atStreamStart );
void Mark_GfxTextureLoad( bool atStreamStart );
void Save_GfxImage( bool atStreamStart );
void Mark_GfxImage( bool atStreamStart );
void Save_GfxImagePtr( bool atStreamStart );
void Mark_GfxImagePtr( bool atStreamStart );
void Save_water_t( bool atStreamStart );
void Mark_water_t( bool atStreamStart );
void Save_MaterialStreamRoutingArray( bool atStreamStart, int count );
void Save_GfxVertexShaderLoadDef( bool atStreamStart );
void Mark_GfxVertexShaderLoadDef( bool atStreamStart );
void Save_GfxPixelShaderLoadDef( bool atStreamStart );
void Mark_GfxPixelShaderLoadDef( bool atStreamStart );
void Save_MaterialVertexShaderProgram( bool atStreamStart );
void Save_MaterialPixelShaderProgram( bool atStreamStart );
void Save_MaterialVertexShader( bool atStreamStart );
void Mark_MaterialVertexShader( bool atStreamStart );
void Save_MaterialVertexShaderPtr( bool atStreamStart );
void Mark_MaterialVertexShaderPtr( bool atStreamStart );
void Save_MaterialPixelShader( bool atStreamStart );
void Mark_MaterialPixelShader( bool atStreamStart );
void Save_MaterialPixelShaderPtr( bool atStreamStart );
void Mark_MaterialPixelShaderPtr( bool atStreamStart );
void Save_MaterialVertexDeclaration( bool atStreamStart );
void Save_MaterialArgumentCodeConst( bool atStreamStart );
void Save_MaterialArgumentDef( bool atStreamStart );
void Save_MaterialShaderArgument( bool atStreamStart );
void Save_MaterialShaderArgumentArray( bool atStreamStart, int count );
void Mark_MaterialShaderArgument( bool atStreamStart );
void Mark_MaterialShaderArgumentArray( bool atStreamStart, int count );
void Save_GfxStateBitsArray( bool atStreamStart, int count );
void Save_MaterialPass( bool atStreamStart );
void Save_MaterialPassArray( bool atStreamStart, int count );
void Mark_MaterialPass( bool atStreamStart );
void Mark_MaterialPassArray( bool atStreamStart, int count );
void Save_MaterialTechnique( bool atStreamStart );
void Save_MaterialConstantDef( bool atStreamStart );
void Save_MaterialConstantDefArray( bool atStreamStart, int count );
void Save_MaterialTextureDefInfo( bool atStreamStart );
void Save_MaterialTextureDef( bool atStreamStart );
void Save_MaterialTextureDefArray( bool atStreamStart, int count );
void Mark_MaterialTextureDefArray( bool atStreamStart, int count );
void Save_MaterialTechniquePtr( bool atStreamStart );
void Save_MaterialTechniquePtrArray( bool atStreamStart, int count );
void Mark_MaterialTechniquePtrArray( bool atStreamStart, int count );
void Save_MaterialTechniqueSet( bool atStreamStart );
void Mark_MaterialTechniqueSet( bool atStreamStart );
void Save_MaterialTechniqueSetPtr( bool atStreamStart );
void Mark_MaterialTechniqueSetPtr( bool atStreamStart );
void Save_Material( bool atStreamStart );
void Mark_Material( bool atStreamStart );
void Save_MaterialHandle( bool atStreamStart );
void Save_MaterialHandleArray( bool atStreamStart, int count );
void Mark_MaterialHandle( bool atStreamStart );
void Mark_MaterialHandleArray( bool atStreamStart, int count );
void Save_ConstraintTypeArray( bool atStreamStart, int count );
void Save_AttachPointTypeArray( bool atStreamStart, int count );
void Save_PhysConstraint( bool atStreamStart );
void Save_PhysConstraintArray( bool atStreamStart, int count );
void Mark_PhysConstraint( bool atStreamStart );
void Mark_PhysConstraintArray( bool atStreamStart, int count );
void Save_PhysConstraints( bool atStreamStart );
void Mark_PhysConstraints( bool atStreamStart );
void Save_PhysConstraintsPtr( bool atStreamStart );
void Mark_PhysConstraintsPtr( bool atStreamStart );
void Save_XPartBitsArray( bool atStreamStart, int count );
void Save_XBoneInfo( bool atStreamStart );
void Save_XBoneInfoArray( bool atStreamStart, int count );
void Save_DObjAnimMat( bool atStreamStart );
void Save_DObjAnimMatArray( bool atStreamStart, int count );
void Save_XSurfaceCollisionAabb( bool atStreamStart );
void Save_XSurfaceCollisionLeafArray( bool atStreamStart, int count );
void Save_XSurfaceCollisionNode( bool atStreamStart );
void Save_XSurfaceCollisionNodeArray( bool atStreamStart, int count );
void Save_XSurfaceCollisionTree( bool atStreamStart );
void Mark_XSurfaceCollisionTree( bool atStreamStart );
void Save_XRigidVertList( bool atStreamStart );
void Save_XRigidVertListArray( bool atStreamStart, int count );
void Mark_XRigidVertListArray( bool atStreamStart, int count );
void Save_XBlendInfoArray( bool atStreamStart, int count );
void Save_XSurfaceVertexInfo( bool atStreamStart );
void Mark_XSurfaceVertexInfo( bool atStreamStart );
void Save_r_index_tArray( bool atStreamStart, int count );
void Save_r_index16_tArray( bool atStreamStart, int count );
void Save_XSurface( bool atStreamStart );
void Save_XSurfaceArray( bool atStreamStart, int count );
void Mark_XSurface( bool atStreamStart );
void Mark_XSurfaceArray( bool atStreamStart, int count );
void Save_cplane_t( bool atStreamStart );
void Save_cplane_tArray( bool atStreamStart, int count );
void Mark_cplane_tArray( bool atStreamStart, int count );
void Save_cbrushside_t( bool atStreamStart );
void Save_cbrushside_tArray( bool atStreamStart, int count );
void Mark_cbrushside_t( bool atStreamStart );
void Mark_cbrushside_tArray( bool atStreamStart, int count );
void Save_cbrushedge_tArray( bool atStreamStart, int count );
void Mark_cbrushedge_tArray( bool atStreamStart, int count );
void Save_Short3Array( bool atStreamStart, int count );
void Save_XModelLodInfo( bool atStreamStart );
void Save_XModelLodInfoArray( bool atStreamStart, int count );
void Save_XModelCollTri( bool atStreamStart );
void Save_XModelCollTriArray( bool atStreamStart, int count );
void Save_XModelCollSurf( bool atStreamStart );
void Save_XModelCollSurfArray( bool atStreamStart, int count );
void Mark_XModelCollSurfArray( bool atStreamStart, int count );
void Save_BrushWrapper( bool atStreamStart );
void Mark_BrushWrapper( bool atStreamStart );
void Save_PhysGeomInfo( bool atStreamStart );
void Save_PhysGeomInfoArray( bool atStreamStart, int count );
void Mark_PhysGeomInfoArray( bool atStreamStart, int count );
void Save_PhysGeomList( bool atStreamStart );
void Mark_PhysGeomList( bool atStreamStart );
void Save_XModel( bool atStreamStart );
void Mark_XModel( bool atStreamStart );
void Save_XModelPtr( bool atStreamStart );
void Save_XModelPtrArray( bool atStreamStart, int count );
void Mark_XModelPtr( bool atStreamStart );
void Mark_XModelPtrArray( bool atStreamStart, int count );
void Save_XModelPiece( bool atStreamStart );
void Save_XModelPieceArray( bool atStreamStart, int count );
void Mark_XModelPieceArray( bool atStreamStart, int count );
void Save_XModelPieces( bool atStreamStart );
void Mark_XModelPieces( bool atStreamStart );
void Save_XModelPiecesPtr( bool atStreamStart );
void Mark_XModelPiecesPtr( bool atStreamStart );
void Save_GfxLightDef( bool atStreamStart );
void Mark_GfxLightDef( bool atStreamStart );
void Save_GfxLightDefPtr( bool atStreamStart );
void Mark_GfxLightDefPtr( bool atStreamStart );
void Save_GfxLight( bool atStreamStart );
void Save_srfTriangles_t( bool atStreamStart );
void Save_GfxSurface( bool atStreamStart );
void Save_GfxSurfaceArray( bool atStreamStart, int count );
void Mark_GfxSurfaceArray( bool atStreamStart, int count );
void Save_GfxStaticModelInst( bool atStreamStart );
void Save_GfxStaticModelInstArray( bool atStreamStart, int count );
void Save_GfxStaticModelDrawInst( bool atStreamStart );
void Save_GfxStaticModelDrawInstArray( bool atStreamStart, int count );
void Mark_GfxStaticModelDrawInstArray( bool atStreamStart, int count );
void Save_DpvsPlane( bool atStreamStart );
void Save_StaticModelIndex( bool atStreamStart );
void Save_StaticModelIndexArray( bool atStreamStart, int count );
void Mark_StaticModelIndexArray( bool atStreamStart, int count );
void Save_GfxAabbTree( bool atStreamStart );
void Save_GfxAabbTreeArray( bool atStreamStart, int count );
void Mark_GfxAabbTreeArray( bool atStreamStart, int count );
void Save_GfxPortal( bool atStreamStart );
void Save_GfxPortalArray( bool atStreamStart, int count );
void Mark_GfxPortal( bool atStreamStart );
void Mark_GfxPortalArray( bool atStreamStart, int count );
void Save_GfxCell( bool atStreamStart );
void Save_GfxCellArray( bool atStreamStart, int count );
void Mark_GfxCell( bool atStreamStart );
void Mark_GfxCellArray( bool atStreamStart, int count );
void Save_GfxCullGroup( bool atStreamStart );
void Save_GfxCullGroupArray( bool atStreamStart, int count );
void Mark_GfxCullGroupArray( bool atStreamStart, int count );
void Save_SunLightParseParams( bool atStreamStart );
void Save_GfxLightGridEntryArray( bool atStreamStart, int count );
void Save_GfxLightGridColorsArray( bool atStreamStart, int count );
void Save_GfxLightGrid( bool atStreamStart );
void Mark_GfxLightGrid( bool atStreamStart );
void Save_GfxWorldVertexData( bool atStreamStart );
void Mark_GfxWorldVertexData( bool atStreamStart );
void Save_GfxWorldVertexLayerData( bool atStreamStart );
void Mark_GfxWorldVertexLayerData( bool atStreamStart );
void Save_GfxReflectionProbe( bool atStreamStart );
void Save_GfxReflectionProbeArray( bool atStreamStart, int count );
void Mark_GfxReflectionProbeArray( bool atStreamStart, int count );
void Save_GfxLightmapArray( bool atStreamStart );
void Save_GfxLightmapArrayArray( bool atStreamStart, int count );
void Mark_GfxLightmapArrayArray( bool atStreamStart, int count );
void Save_sunflare_t( bool atStreamStart );
void Save_MaterialMemory( bool atStreamStart );
void Save_MaterialMemoryArray( bool atStreamStart, int count );
void Mark_MaterialMemoryArray( bool atStreamStart, int count );
void Save_GfxShadowGeometry( bool atStreamStart );
void Save_GfxShadowGeometryArray( bool atStreamStart, int count );
void Mark_GfxShadowGeometry( bool atStreamStart );
void Mark_GfxShadowGeometryArray( bool atStreamStart, int count );
void Save_GfxWaterBuffer( bool atStreamStart );
void Save_GfxWaterBufferArray( bool atStreamStart, int count );
void Mark_GfxWaterBufferArray( bool atStreamStart, int count );
void Save_GfxWorldLodChain( bool atStreamStart );
void Save_GfxWorldLodChainArray( bool atStreamStart, int count );
void Save_GfxWorldLodInfo( bool atStreamStart );
void Save_GfxWorldLodInfoArray( bool atStreamStart, int count );
void Save_GfxLightCorona( bool atStreamStart );
void Save_GfxLightCoronaArray( bool atStreamStart, int count );
void Save_GfxLightRegionAxis( bool atStreamStart );
void Save_GfxLightRegionAxisArray( bool atStreamStart, int count );
void Save_GfxLightRegionHull( bool atStreamStart );
void Save_GfxLightRegionHullArray( bool atStreamStart, int count );
void Mark_GfxLightRegionHullArray( bool atStreamStart, int count );
void Save_GfxLightRegion( bool atStreamStart );
void Save_GfxLightRegionArray( bool atStreamStart, int count );
void Mark_GfxLightRegionArray( bool atStreamStart, int count );
void Save_GfxWorldDpvsPlanes( bool atStreamStart );
void Mark_GfxWorldDpvsPlanes( bool atStreamStart );
void Save_GfxWorldDpvsStatic( bool atStreamStart );
void Mark_GfxWorldDpvsStatic( bool atStreamStart );
void Save_GfxWorldDpvsDynamic( bool atStreamStart );
void Mark_GfxWorldDpvsDynamic( bool atStreamStart );
void Save_GfxWorld( bool atStreamStart );
void Mark_GfxWorld( bool atStreamStart );
void Save_GfxWorldPtr( bool atStreamStart );
void Mark_GfxWorldPtr( bool atStreamStart );
void Save_snd_limit_type_tArray( bool atStreamStart, int count );
void Save_snd_randomize_type_tArray( bool atStreamStart, int count );
void Save_snd_curve_t( bool atStreamStart );
void Save_snd_curve_tArray( bool atStreamStart, int count );
void Save_snd_bus_info_t( bool atStreamStart );
void Save_snd_bus_info_tArray( bool atStreamStart, int count );
void Save_snd_reverb_patch_t( bool atStreamStart );
void Save_snd_reverb_patch_tArray( bool atStreamStart, int count );
void Save_snd_speaker_map( bool atStreamStart );
void Save_snd_speaker_mapArray( bool atStreamStart, int count );
void Save_snd_speaker_map_setArray( bool atStreamStart, int count );
void Save_snd_master_effect_t( bool atStreamStart );
void Save_snd_master_effect_tArray( bool atStreamStart, int count );
void Save_SndDriverGlobals( bool atStreamStart );
void Save_SndDriverGlobalsPtr( bool atStreamStart );
void Mark_SndDriverGlobalsPtr( bool atStreamStart );
void Save_PackIndexHeader( bool atStreamStart );
void Save_PackIndexEntry( bool atStreamStart );
void Save_PackIndexEntryArray( bool atStreamStart, int count );
void Save_PackIndex( bool atStreamStart );
void Mark_PackIndex( bool atStreamStart );
void Save_PackIndexPtr( bool atStreamStart );
void Mark_PackIndexPtr( bool atStreamStart );
void Save_XA2Sound( bool atStreamStart );
void Save_StreamFileName( bool atStreamStart );
void Save_LoadedSound( bool atStreamStart );
void Mark_LoadedSound( bool atStreamStart );
void Save_LoadedSoundPtr( bool atStreamStart );
void Mark_LoadedSoundPtr( bool atStreamStart );
void Save_PrimedSound( bool atStreamStart );
void Mark_PrimedSound( bool atStreamStart );
void Save_PrimedSoundPtr( bool atStreamStart );
void Mark_PrimedSoundPtr( bool atStreamStart );
void Save_StreamedSound( bool atStreamStart );
void Mark_StreamedSound( bool atStreamStart );
void Save_SoundFileRef( bool atStreamStart );
void Save_SoundFile( bool atStreamStart );
void Mark_SoundFile( bool atStreamStart );
void Save_snd_alias_t( bool atStreamStart );
void Save_snd_alias_tArray( bool atStreamStart, int count );
void Mark_snd_alias_t( bool atStreamStart );
void Mark_snd_alias_tArray( bool atStreamStart, int count );
void Save_snd_alias_list_t( bool atStreamStart );
void Mark_snd_alias_list_t( bool atStreamStart );
void Save_snd_alias_list_ptr( bool atStreamStart );
void Mark_snd_alias_list_ptr( bool atStreamStart );
void Save_snd_alias_list_nameArray( bool atStreamStart, int count );
void Mark_snd_alias_list_nameArray( bool atStreamStart, int count );
void Save_FxFloatRange( bool atStreamStart );
void Save_FxFloatRangeArray( bool atStreamStart, int count );
void Save_FxIntRange( bool atStreamStart );
void Save_FxElemDefFlags( bool atStreamStart );
void Save_FxElemVisualState( bool atStreamStart );
void Save_FxElemVisStateSample( bool atStreamStart );
void Save_FxElemVisStateSampleArray( bool atStreamStart, int count );
void Save_FxElemVec3Range( bool atStreamStart );
void Save_FxElemVelStateInFrame( bool atStreamStart );
void Save_FxElemVelStateSample( bool atStreamStart );
void Save_FxElemVelStateSampleArray( bool atStreamStart, int count );
void Save_FxElemAtlas( bool atStreamStart );
void Save_FxSpawnDefLooping( bool atStreamStart );
void Save_FxSpawnDefOneShot( bool atStreamStart );
void Save_FxSpawnDef( bool atStreamStart );
void Save_FxTrailVertex( bool atStreamStart );
void Save_FxTrailVertexArray( bool atStreamStart, int count );
void Save_FxTrailDef( bool atStreamStart );
void Mark_FxTrailDef( bool atStreamStart );
void Save_FxElemMarkVisualsArray( bool atStreamStart, int count );
void Mark_FxElemMarkVisualsArray( bool atStreamStart, int count );
void Save_FxElemVisuals( bool atStreamStart );
void Save_FxElemVisualsArray( bool atStreamStart, int count );
void Mark_FxElemVisuals( bool atStreamStart );
void Mark_FxElemVisualsArray( bool atStreamStart, int count );
void Save_FxElemDefVisuals( bool atStreamStart );
void Mark_FxElemDefVisuals( bool atStreamStart );
void Save_FxElemDef( bool atStreamStart );
void Save_FxElemDefArray( bool atStreamStart, int count );
void Mark_FxElemDef( bool atStreamStart );
void Mark_FxElemDefArray( bool atStreamStart, int count );
void Save_FxEffectDef( bool atStreamStart );
void Mark_FxEffectDef( bool atStreamStart );
void Save_FxEffectDefHandle( bool atStreamStart );
void Save_FxEffectDefHandleArray( bool atStreamStart, int count );
void Mark_FxEffectDefHandle( bool atStreamStart );
void Mark_FxEffectDefHandleArray( bool atStreamStart, int count );
void Save_MapEnts( bool atStreamStart );
void Mark_MapEnts( bool atStreamStart );
void Save_MapEntsPtr( bool atStreamStart );
void Mark_MapEntsPtr( bool atStreamStart );
void Save_ComPrimaryLight( bool atStreamStart );
void Save_ComPrimaryLightArray( bool atStreamStart, int count );
void Mark_ComPrimaryLightArray( bool atStreamStart, int count );
void Save_ComWaterCellArray( bool atStreamStart, int count );
void Save_ComBurnableCell( bool atStreamStart );
void Save_ComBurnableCellArray( bool atStreamStart, int count );
void Mark_ComBurnableCellArray( bool atStreamStart, int count );
void Save_ComWaterHeader( bool atStreamStart );
void Save_ComBurnableHeader( bool atStreamStart );
void Save_ComWorld( bool atStreamStart );
void Mark_ComWorld( bool atStreamStart );
void Save_ComWorldPtr( bool atStreamStart );
void Mark_ComWorldPtr( bool atStreamStart );
void Save_cNode_t( bool atStreamStart );
void Save_cNode_tArray( bool atStreamStart, int count );
void Mark_cNode_tArray( bool atStreamStart, int count );
void Save_cLeaf_t( bool atStreamStart );
void Save_cLeaf_tArray( bool atStreamStart, int count );
void Save_LeafBrush( bool atStreamStart );
void Save_LeafBrushArray( bool atStreamStart, int count );
void Mark_LeafBrushArray( bool atStreamStart, int count );
void Save_cLeafBrushNodeLeaf_t( bool atStreamStart );
void Save_cLeafBrushNodeChildren_t( bool atStreamStart );
void Save_cLeafBrushNodeData_t( bool atStreamStart );
void Save_cLeafBrushNode_t( bool atStreamStart );
void Save_cLeafBrushNode_tArray( bool atStreamStart, int count );
void Mark_cLeafBrushNode_tArray( bool atStreamStart, int count );
void Save_CollisionBorder( bool atStreamStart );
void Save_CollisionBorderArray( bool atStreamStart, int count );
void Mark_CollisionBorderArray( bool atStreamStart, int count );
void Save_CollisionPartition( bool atStreamStart );
void Save_CollisionPartitionArray( bool atStreamStart, int count );
void Mark_CollisionPartitionArray( bool atStreamStart, int count );
void Save_CollisionAabbTree( bool atStreamStart );
void Save_CollisionAabbTreeArray( bool atStreamStart, int count );
void Save_cmodel_t( bool atStreamStart );
void Save_cmodel_tArray( bool atStreamStart, int count );
void Save_AxialMaterialNumArray( bool atStreamStart, int count );
void Save_cbrush_t( bool atStreamStart );
void Save_cbrush_tArray( bool atStreamStart, int count );
void Mark_cbrush_t( bool atStreamStart );
void Mark_cbrush_tArray( bool atStreamStart, int count );
void Save_cStaticModel_t( bool atStreamStart );
void Save_cStaticModel_tArray( bool atStreamStart, int count );
void Mark_cStaticModel_tArray( bool atStreamStart, int count );
void Save_DynEntityTypeArray( bool atStreamStart, int count );
void Save_DynEntityDef( bool atStreamStart );
void Save_DynEntityDefArray( bool atStreamStart, int count );
void Mark_DynEntityDef( bool atStreamStart );
void Mark_DynEntityDefArray( bool atStreamStart, int count );
void Save_clipMap_t( bool atStreamStart );
void Mark_clipMap_t( bool atStreamStart );
void Save_clipMap_ptr( bool atStreamStart );
void Mark_clipMap_ptr( bool atStreamStart );
void Save_GlyphArray( bool atStreamStart, int count );
void Save_Font( bool atStreamStart );
void Mark_Font( bool atStreamStart );
void Save_FontHandle( bool atStreamStart );
void Mark_FontHandle( bool atStreamStart );
void Save_operandInternalDataUnion( bool atStreamStart );
void Save_operandDataType( bool atStreamStart );
void Save_Operand( bool atStreamStart );
void Mark_Operand( bool atStreamStart );
void Save_Operator( bool atStreamStart );
void Save_entryInternalData( bool atStreamStart );
void Save_expressionEntryType( bool atStreamStart );
void Save_expressionEntry( bool atStreamStart );
void Save_expressionEntry_ptr( bool atStreamStart );
void Save_expressionEntry_ptrArray( bool atStreamStart, int count );
void Mark_expressionEntry_ptr( bool atStreamStart );
void Mark_expressionEntry_ptrArray( bool atStreamStart, int count );
void Save_statement( bool atStreamStart );
void Save_columnInfo_t( bool atStreamStart );
void Save_columnInfo_tArray( bool atStreamStart, int count );
void Save_rectDef_t( bool atStreamStart );
void Save_UiRectangleArray( bool atStreamStart, int count );
void Save_listBoxDef_t( bool atStreamStart );
void Mark_listBoxDef_t( bool atStreamStart );
void Save_listBoxDef_ptr( bool atStreamStart );
void Save_editFieldDef_t( bool atStreamStart );
void Save_editFieldDef_ptr( bool atStreamStart );
void Mark_editFieldDef_ptr( bool atStreamStart );
void Save_multiDef_t( bool atStreamStart );
void Mark_multiDef_t( bool atStreamStart );
void Save_multiDef_ptr( bool atStreamStart );
void Mark_multiDef_ptr( bool atStreamStart );
void Save_windowDef_t( bool atStreamStart );
void Mark_windowDef_t( bool atStreamStart );
void Save_ItemKeyHandlerNext( bool atStreamStart );
void Save_ItemKeyHandler( bool atStreamStart );
void Mark_ItemKeyHandler( bool atStreamStart );
void Save_itemDefData_t( bool atStreamStart );
void Mark_itemDefData_t( bool atStreamStart );
void Save_itemDef_t( bool atStreamStart );
void Mark_itemDef_t( bool atStreamStart );
void Save_itemDef_ptr( bool atStreamStart );
void Save_itemDef_ptrArray( bool atStreamStart, int count );
void Mark_itemDef_ptrArray( bool atStreamStart, int count );
void Save_menuDef_t( bool atStreamStart );
void Mark_menuDef_t( bool atStreamStart );
void Save_menuDef_ptr( bool atStreamStart );
void Save_menuDef_ptrArray( bool atStreamStart, int count );
void Mark_menuDef_ptr( bool atStreamStart );
void Mark_menuDef_ptrArray( bool atStreamStart, int count );
void Save_MenuList( bool atStreamStart );
void Mark_MenuList( bool atStreamStart );
void Save_MenuListPtr( bool atStreamStart );
void Mark_MenuListPtr( bool atStreamStart );
void Save_LocalizeEntry( bool atStreamStart );
void Mark_LocalizeEntry( bool atStreamStart );
void Save_LocalizeEntryPtr( bool atStreamStart );
void Mark_LocalizeEntryPtr( bool atStreamStart );
void Save_DestructibleModel( bool atStreamStart );
void Save_DestructibleModelArray( bool atStreamStart, int count );
void Mark_DestructibleModel( bool atStreamStart );
void Mark_DestructibleModelArray( bool atStreamStart, int count );
void Save_DestructiblePiece( bool atStreamStart );
void Save_DestructiblePieceArray( bool atStreamStart, int count );
void Mark_DestructiblePiece( bool atStreamStart );
void Mark_DestructiblePieceArray( bool atStreamStart, int count );
void Save_DestructibleDef( bool atStreamStart );
void Mark_DestructibleDef( bool atStreamStart );
void Save_DestructibleDefPtr( bool atStreamStart );
void Mark_DestructibleDefPtr( bool atStreamStart );
void Save_weapType_tArray( bool atStreamStart, int count );
void Save_weapClass_tArray( bool atStreamStart, int count );
void Save_PenetrateTypeArray( bool atStreamStart, int count );
void Save_ImpactTypeArray( bool atStreamStart, int count );
void Save_weapInventoryType_tArray( bool atStreamStart, int count );
void Save_weapFireType_tArray( bool atStreamStart, int count );
void Save_weapClipType_tArray( bool atStreamStart, int count );
void Save_OffhandClassArray( bool atStreamStart, int count );
void Save_weapStance_tArray( bool atStreamStart, int count );
void Save_activeReticleType_tArray( bool atStreamStart, int count );
void Save_weaponIconRatioType_tArray( bool atStreamStart, int count );
void Save_ammoCounterClipType_tArray( bool atStreamStart, int count );
void Save_weapOverlayReticle_tArray( bool atStreamStart, int count );
void Save_WeapOverlayInteface_tArray( bool atStreamStart, int count );
void Save_weapProjExposion_tArray( bool atStreamStart, int count );
void Save_WeapStickinessTypeArray( bool atStreamStart, int count );
void Save_guidedMissileType_tArray( bool atStreamStart, int count );
void Save_flameTable( bool atStreamStart );
void Mark_flameTable( bool atStreamStart );
void Save_WeaponDef( bool atStreamStart );
void Mark_WeaponDef( bool atStreamStart );
void Save_WeaponDefPtr( bool atStreamStart );
void Mark_WeaponDefPtr( bool atStreamStart );
void Save_RawFile( bool atStreamStart );
void Mark_RawFile( bool atStreamStart );
void Save_RawFilePtr( bool atStreamStart );
void Mark_RawFilePtr( bool atStreamStart );
void Save_StringTable( bool atStreamStart );
void Mark_StringTable( bool atStreamStart );
void Save_StringTablePtr( bool atStreamStart );
void Mark_StringTablePtr( bool atStreamStart );
void Save_FxImpactEntry( bool atStreamStart );
void Save_FxImpactEntryArray( bool atStreamStart, int count );
void Mark_FxImpactEntryArray( bool atStreamStart, int count );
void Save_FxImpactTable( bool atStreamStart );
void Mark_FxImpactTable( bool atStreamStart );
void Save_FxImpactTablePtr( bool atStreamStart );
void Mark_FxImpactTablePtr( bool atStreamStart );
void Save_PathData( bool atStreamStart );
void Mark_PathData( bool atStreamStart );
void Save_GameWorldSp( bool atStreamStart );
void Mark_GameWorldSp( bool atStreamStart );
void Save_GameWorldSpPtr( bool atStreamStart );
void Mark_GameWorldSpPtr( bool atStreamStart );
void Save_GameWorldMp( bool atStreamStart );
void Mark_GameWorldMp( bool atStreamStart );
void Save_GameWorldMpPtr( bool atStreamStart );
void Mark_GameWorldMpPtr( bool atStreamStart );
void Save_nodeTypeArray( bool atStreamStart, int count );
void Save_pathlink_t( bool atStreamStart );
void Save_pathlink_tArray( bool atStreamStart, int count );
void Save_pathnode_constant_t( bool atStreamStart );
void Mark_pathnode_constant_t( bool atStreamStart );
void Save_pathnode_tArray( bool atStreamStart, int count );
void Mark_pathnode_tArray( bool atStreamStart, int count );
void Save_pathbasenode_tArray( bool atStreamStart, int count );
void Save_pathnode_tree_nodes_t( bool atStreamStart );
void Mark_pathnode_tree_nodes_t( bool atStreamStart );
void Save_pathnode_tree_ptr( bool atStreamStart );
void Save_pathnode_tree_ptrArray( bool atStreamStart, int count );
void Mark_pathnode_tree_ptrArray( bool atStreamStart, int count );
void Save_pathnode_tree_info_t( bool atStreamStart );
void Save_pathnode_tree_t( bool atStreamStart );
void Save_pathnode_tree_tArray( bool atStreamStart, int count );
void Mark_pathnode_tree_t( bool atStreamStart );
void Mark_pathnode_tree_tArray( bool atStreamStart, int count );
void Save_XAssetTypeArray( bool atStreamStart, int count );
void Save_XAssetHeader( bool atStreamStart );
void Mark_XAssetHeader( bool atStreamStart );
void Save_XAsset( bool atStreamStart );
void Save_XAssetArray( bool atStreamStart, int count );
void Mark_XAssetArray( bool atStreamStart, int count );
XAssetList *AllocSave_XAssetList();
void Save_XAssetList( bool atStreamStart );
void Mark_XAssetList( bool atStreamStart );
static pathbasenode_t *AllocSave_pathbasenode_t();
static pathnode_t *AllocSave_pathnode_t();
static pathnode_tree_t *AllocSave_pathnode_tree_t();
static void Mark_pathbasenode_tArray( bool atStreamStart, int count );

static char *AllocSave_char();
static void Save_char( bool atStreamStart );
static void Mark_char( bool atStreamStart );
static void Mark_charArray( bool atStreamStart, int count );
static byte *AllocSave_byte();
static void Save_byte( bool atStreamStart );
static void Mark_byte( bool atStreamStart );
static void Mark_byteArray( bool atStreamStart, int count );
static ConstChar *AllocSave_ConstChar();
static void Save_ConstChar( bool atStreamStart );
static void Mark_ConstChar( bool atStreamStart );
static void Mark_ConstCharArray( bool atStreamStart, int count );
static int *AllocSave_int();
static void Save_int( bool atStreamStart );
static void Mark_int( bool atStreamStart );
static void Mark_intArray( bool atStreamStart, int count );
static unsigned int *AllocSave_unsigned();
static void Save_unsigned( bool atStreamStart );
static void Mark_unsigned( bool atStreamStart );
static void Mark_unsignedArray( bool atStreamStart, int count );
static unsigned int *AllocSave_DWORD();
static void Save_DWORD( bool atStreamStart );
static void Mark_DWORD( bool atStreamStart );
static void Mark_DWORDArray( bool atStreamStart, int count );
static uint *AllocSave_uint();
static void Mark_uint( bool atStreamStart );
static void Mark_uintArray( bool atStreamStart, int count );
static void Save_PackedUnitVec( bool atStreamStart );
static uint32_t *AllocSave_uint32_t();
static void Save_uint32_t( bool atStreamStart );
static void Mark_uint32_t( bool atStreamStart );
static void Mark_uint32_tArray( bool atStreamStart, int count );
static unsigned char *AllocSave_raw_byte();
static void Save_raw_byteArray( bool atStreamStart, int count );
static void Mark_raw_byteArray( bool atStreamStart, int count );
static unsigned char *AllocSave_raw_byte16();
static void Save_raw_byte16Array( bool atStreamStart, int count );
static void Mark_raw_byte16Array( bool atStreamStart, int count );
static unsigned int *AllocSave_raw_uint();
static void Save_raw_uintArray( bool atStreamStart, int count );
static void Mark_raw_uintArray( bool atStreamStart, int count );
static unsigned int *AllocSave_raw_uint128();
static void Save_raw_uint128Array( bool atStreamStart, int count );
static void Mark_raw_uint128Array( bool atStreamStart, int count );
static float *AllocSave_float();
static void Save_float( bool atStreamStart );
static void Mark_float( bool atStreamStart );
static void Mark_floatArray( bool atStreamStart, int count );
static vec2_t *AllocSave_vec2_t();
static void Save_vec2_t( bool atStreamStart );
static void Mark_vec2_tArray( bool atStreamStart, int count );
static vec3_t *AllocSave_vec3_t();
static void Mark_vec3_tArray( bool atStreamStart, int count );
static vec4_t *AllocSave_vec4_t();
static void Save_vec4_t( bool atStreamStart );
static void Mark_vec4_tArray( bool atStreamStart, int count );
static shared_vec3_t *AllocSave_shared_vec3_t();
static void Save_shared_vec3_t( bool atStreamStart );
static void Mark_shared_vec3_t( bool atStreamStart );
static short *AllocSave_short();
static void Save_short( bool atStreamStart );
static void Mark_short( bool atStreamStart );
static void Mark_shortArray( bool atStreamStart, int count );
static int16_t *AllocSave_int16_t();
static void Save_int16_t( bool atStreamStart );
static void Mark_int16_t( bool atStreamStart );
static void Mark_int16_tArray( bool atStreamStart, int count );
static ushort *AllocSave_ushort();
static void Save_ushort( bool atStreamStart );
static void Mark_ushort( bool atStreamStart );
static void Mark_ushortArray( bool atStreamStart, int count );
static XQuat2 *AllocSave_XQuat2();
static void Mark_XQuat2Array( bool atStreamStart, int count );
static void Mark_XQuat2( bool atStreamStart );
static void Mark_vec3_t( bool atStreamStart );
static UnsignedShort *AllocSave_UnsignedShort();
static void Save_UnsignedShort( bool atStreamStart );
static void Mark_UnsignedShort( bool atStreamStart );
static void Mark_UnsignedShortArray( bool atStreamStart, int count );
static ByteVec *AllocSave_ByteVec();
static void Save_ByteVec( bool atStreamStart );
static void Mark_ByteVec( bool atStreamStart );
static void Mark_ByteVecArray( bool atStreamStart, int count );
static ScriptString *AllocSave_ScriptString();
static void Save_ScriptString( bool atStreamStart );
static void Mark_ScriptString( bool atStreamStart );
static TempString *AllocSave_TempString();
static XString *AllocSave_XString();
static XString * *AllocSave_XStringPtr();
static ScriptStringList *AllocSave_ScriptStringList();
static void Mark_ScriptStringList( bool atStreamStart );
static complex_t *AllocSave_complex_t();
static void Mark_complex_tArray( bool atStreamStart, int count );
static dmaterial_t *AllocSave_dmaterial_t();
static void Mark_dmaterial_tArray( bool atStreamStart, int count );
static MaterialInfo *AllocSave_MaterialInfo();
static void Mark_MaterialInfo( bool atStreamStart );
static uint16_t *AllocSave_uint16_t();
static void Save_uint16_t( bool atStreamStart );
static void Mark_uint16_t( bool atStreamStart );
static void Mark_uint16_tArray( bool atStreamStart, int count );
static GfxWorldVertex *AllocSave_GfxWorldVertex();
static GfxWorldVertex0 *AllocSave_GfxWorldVertex0();
static void Save_GfxWorldVertex0( bool atStreamStart );
static void Mark_GfxWorldVertex0Array( bool atStreamStart, int count );
static GfxPackedVertex *AllocSave_GfxPackedVertex();
static GfxPackedVertex0 *AllocSave_GfxPackedVertex0();
static void Save_GfxPackedVertex0( bool atStreamStart );
static void Mark_GfxPackedVertex0Array( bool atStreamStart, int count );
static GfxPlacement *AllocSave_GfxPlacement();
static GfxScaledPlacement *AllocSave_GfxPackedPlacement();
static GfxBrushModel *AllocSave_GfxBrushModel();
static void Mark_GfxBrushModelArray( bool atStreamStart, int count );

void Save_qboolean( bool atStreamStart )
{
	Save_Stream( atStreamStart, varqboolean, sizeof( qboolean ), (void **)&outqboolean );
	varint = reinterpret_cast< int * >( varqboolean );
	streamint = reinterpret_cast< int * >( streamqboolean );
	outint = reinterpret_cast< int * >( outqboolean );
	Save_int( false );
}

static void Save_unsigned( bool atStreamStart )
{
	Save_Stream( atStreamStart, varunsigned, sizeof( unsigned int ), (void **)&outunsigned );
	Save_unsignedEndian( varunsigned, outunsigned );
}

static void Save_uint32_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varuint32_t, sizeof( uint32_t ), (void **)&outuint32_t );
	Save_uint32_tEndian( varuint32_t, outuint32_t );
}

static void Mark_byteArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varbyte, count * sizeof( byte ) );
}

void Save_unsignedArray( bool atStreamStart, int count )
{
	unsigned int *var;
	unsigned int *stream;
	unsigned int *out;
	int i;

	Save_Stream( atStreamStart, varunsigned, count * sizeof( unsigned int ), (void **)&outunsigned );
	var = varunsigned;
	stream = streamunsigned;
	out = outunsigned;
	for ( i = 0; i < count; ++i )
	{
		varunsigned = var;
		streamunsigned = stream;
		outunsigned = out;
		Save_unsigned( false );
		++var;
		++stream;
		++out;
	}
}

void Save_uint32_tArray( bool atStreamStart, int count )
{
	uint32_t *var;
	uint32_t *stream;
	uint32_t *out;
	int i;

	Save_Stream( atStreamStart, varuint32_t, count * sizeof( uint32_t ), (void **)&outuint32_t );
	var = varuint32_t;
	stream = streamuint32_t;
	out = outuint32_t;
	for ( i = 0; i < count; ++i )
	{
		varuint32_t = var;
		streamuint32_t = stream;
		outuint32_t = out;
		Save_uint32_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_int16_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varint16_t, sizeof( int16_t ), (void **)&outint16_t );
	Save_int16_tEndian( varint16_t, outint16_t );
}

void Save_int16_tArray( bool atStreamStart, int count )
{
	int16_t *var;
	int16_t *stream;
	int16_t *out;
	int i;

	Save_Stream( atStreamStart, varint16_t, count * sizeof( int16_t ), (void **)&outint16_t );
	var = varint16_t;
	stream = streamint16_t;
	out = outint16_t;
	for ( i = 0; i < count; ++i )
	{
		varint16_t = var;
		streamint16_t = stream;
		outint16_t = out;
		Save_int16_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_int( bool atStreamStart )
{
	Save_Stream( atStreamStart, varint, sizeof( int ), (void **)&outint );
	Save_intEndian( varint, outint );
}

void Save_intArray( bool atStreamStart, int count )
{
	int *var;
	int *stream;
	int *out;
	int i;

	Save_Stream( atStreamStart, varint, count * sizeof( int ), (void **)&outint );
	var = varint;
	stream = streamint;
	out = outint;
	for ( i = 0; i < count; ++i )
	{
		varint = var;
		streamint = stream;
		outint = out;
		Save_int( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_DWORD( bool atStreamStart )
{
	Save_Stream( atStreamStart, varDWORD, sizeof( unsigned int ), (void **)&outDWORD );
	Save_DWORDEndian( varDWORD, outDWORD );
}

void Save_DWORDArray( bool atStreamStart, int count )
{
	unsigned int *var;
	unsigned int *stream;
	unsigned int *out;
	int i;

	Save_Stream( atStreamStart, varDWORD, count * sizeof( unsigned int ), (void **)&outDWORD );
	var = varDWORD;
	stream = streamDWORD;
	out = outDWORD;
	for ( i = 0; i < count; ++i )
	{
		varDWORD = var;
		streamDWORD = stream;
		outDWORD = out;
		Save_DWORD( false );
		++var;
		++stream;
		++out;
	}
}

void Save_uint( bool atStreamStart )
{
	Save_Stream( atStreamStart, varuint, sizeof( uint ), (void **)&outuint );
	Save_uintEndian( varuint, outuint );
}

void Save_uintArray( bool atStreamStart, int count )
{
	uint *var;
	uint *stream;
	uint *out;
	int i;

	Save_Stream( atStreamStart, varuint, count * sizeof( uint ), (void **)&outuint );
	var = varuint;
	stream = streamuint;
	out = outuint;
	for ( i = 0; i < count; ++i )
	{
		varuint = var;
		streamuint = stream;
		outuint = out;
		Save_uint( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_float( bool atStreamStart )
{
	Save_Stream( atStreamStart, varfloat, sizeof( float ), (void **)&outfloat );
	Save_floatEndian( varfloat, outfloat );
}

void Save_floatArray( bool atStreamStart, int count )
{
	float *var;
	float *stream;
	float *out;
	int i;

	Save_Stream( atStreamStart, varfloat, count * sizeof( float ), (void **)&outfloat );
	var = varfloat;
	stream = streamfloat;
	out = outfloat;
	for ( i = 0; i < count; ++i )
	{
		varfloat = var;
		streamfloat = stream;
		outfloat = out;
		Save_float( false );
		++var;
		++stream;
		++out;
	}
}

void Save_vec_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec_t, sizeof( vec_t ), (void **)&outvec_t );
	varfloat = reinterpret_cast< float * >( varvec_t );
	streamfloat = reinterpret_cast< float * >( streamvec_t );
	outfloat = reinterpret_cast< float * >( outvec_t );
	Save_float( false );
}

static void Save_vec2_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec2_t, sizeof( vec2_t ), (void **)&outvec2_t );
	varfloat = *varvec2_t;
	streamfloat = *streamvec2_t;
	outfloat = *outvec2_t;
	Save_floatArray( false, 2 );
}

void Save_vec2_tArray( bool atStreamStart, int count )
{
	vec2_t *var;
	vec2_t *stream;
	vec2_t *out;
	int i;

	Save_Stream( atStreamStart, varvec2_t, count * sizeof( vec2_t ), (void **)&outvec2_t );
	var = varvec2_t;
	stream = streamvec2_t;
	out = outvec2_t;
	for ( i = 0; i < count; ++i )
	{
		varvec2_t = var;
		streamvec2_t = stream;
		outvec2_t = out;
		Save_vec2_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_vec4_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec4_t, sizeof( vec4_t ), (void **)&outvec4_t );
	varfloat = *varvec4_t;
	streamfloat = *streamvec4_t;
	outfloat = *outvec4_t;
	Save_floatArray( false, 4 );
}

void Save_vec3_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varvec3_t, sizeof( vec3_t ), (void **)&outvec3_t );
	varfloat = *varvec3_t;
	streamfloat = *streamvec3_t;
	outfloat = *outvec3_t;
	Save_floatArray( false, 3 );
}

void Save_vec3_tArray( bool atStreamStart, int count )
{
	vec3_t *var;
	vec3_t *stream;
	vec3_t *out;
	int i;

	Save_Stream( atStreamStart, varvec3_t, count * sizeof( vec3_t ), (void **)&outvec3_t );
	var = varvec3_t;
	stream = streamvec3_t;
	out = outvec3_t;
	for ( i = 0; i < count; ++i )
	{
		varvec3_t = var;
		streamvec3_t = stream;
		outvec3_t = out;
		Save_vec3_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_vec4_tArray( bool atStreamStart, int count )
{
	vec4_t *var;
	vec4_t *stream;
	vec4_t *out;
	int i;

	Save_Stream( atStreamStart, varvec4_t, count * sizeof( vec4_t ), (void **)&outvec4_t );
	var = varvec4_t;
	stream = streamvec4_t;
	out = outvec4_t;
	for ( i = 0; i < count; ++i )
	{
		varvec4_t = var;
		streamvec4_t = stream;
		outvec4_t = out;
		Save_vec4_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_shared_vec3_t( bool atStreamStart )
{
	DB_AddStreamPointer( varshared_vec3_t, streamshared_vec3_t );
	Save_Stream( atStreamStart, varshared_vec3_t, sizeof( shared_vec3_t ), (void **)&outshared_vec3_t );
	varfloat = *varshared_vec3_t;
	streamfloat = *streamshared_vec3_t;
	outfloat = *outshared_vec3_t;
	Save_floatArray( false, 3 );
}

void Save_shared_vec3_tArray( bool atStreamStart, int count )
{
	shared_vec3_t *var;
	shared_vec3_t *stream;
	shared_vec3_t *out;
	int i;

	Save_Stream( atStreamStart, varshared_vec3_t, count * sizeof( shared_vec3_t ), (void **)&outshared_vec3_t );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamPointer( &varshared_vec3_t[i], &streamshared_vec3_t[i] );
	}
	var = varshared_vec3_t;
	stream = streamshared_vec3_t;
	out = outshared_vec3_t;
	for ( i = 0; i < count; ++i )
	{
		varshared_vec3_t = var;
		streamshared_vec3_t = stream;
		outshared_vec3_t = out;
		Save_shared_vec3_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_short( bool atStreamStart )
{
	Save_Stream( atStreamStart, varshort, sizeof( short ), (void **)&outshort );
	Save_shortEndian( varshort, outshort );
}

void Save_shortArray( bool atStreamStart, int count )
{
	short *var;
	short *stream;
	short *out;
	int i;

	Save_Stream( atStreamStart, varshort, count * sizeof( short ), (void **)&outshort );
	var = varshort;
	stream = streamshort;
	out = outshort;
	for ( i = 0; i < count; ++i )
	{
		varshort = var;
		streamshort = stream;
		outshort = out;
		Save_short( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_uint16_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varuint16_t, sizeof( uint16_t ), (void **)&outuint16_t );
	Save_uint16_tEndian( varuint16_t, outuint16_t );
}

void Save_uint16_tArray( bool atStreamStart, int count )
{
	uint16_t *var;
	uint16_t *stream;
	uint16_t *out;
	int i;

	Save_Stream( atStreamStart, varuint16_t, count * sizeof( uint16_t ), (void **)&outuint16_t );
	var = varuint16_t;
	stream = streamuint16_t;
	out = outuint16_t;
	for ( i = 0; i < count; ++i )
	{
		varuint16_t = var;
		streamuint16_t = stream;
		outuint16_t = out;
		Save_uint16_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_ushort( bool atStreamStart )
{
	Save_Stream( atStreamStart, varushort, sizeof( ushort ), (void **)&outushort );
	Save_ushortEndian( varushort, outushort );
}

void Save_ushortArray( bool atStreamStart, int count )
{
	ushort *var;
	ushort *stream;
	ushort *out;
	int i;

	Save_Stream( atStreamStart, varushort, count * sizeof( ushort ), (void **)&outushort );
	var = varushort;
	stream = streamushort;
	out = outushort;
	for ( i = 0; i < count; ++i )
	{
		varushort = var;
		streamushort = stream;
		outushort = out;
		Save_ushort( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XQuat2( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXQuat2, sizeof( XQuat2 ), (void **)&outXQuat2 );
	varshort = *varXQuat2;
	streamshort = *streamXQuat2;
	outshort = *outXQuat2;
	Save_shortArray( false, 2 );
}

void Save_XQuat2Array( bool atStreamStart, int count )
{
	XQuat2 *var;
	XQuat2 *stream;
	XQuat2 *out;
	int i;

	Save_Stream( atStreamStart, varXQuat2, count * sizeof( XQuat2 ), (void **)&outXQuat2 );
	var = varXQuat2;
	stream = streamXQuat2;
	out = outXQuat2;
	for ( i = 0; i < count; ++i )
	{
		varXQuat2 = var;
		streamXQuat2 = stream;
		outXQuat2 = out;
		Save_XQuat2( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_UnsignedShort( bool atStreamStart )
{
	Save_Stream( atStreamStart, varUnsignedShort, sizeof( UnsignedShort ), (void **)&outUnsignedShort );
	Save_UnsignedShortEndian( varUnsignedShort, outUnsignedShort );
}

void Save_UnsignedShortArray( bool atStreamStart, int count )
{
	UnsignedShort *var;
	UnsignedShort *stream;
	UnsignedShort *out;
	int i;

	Save_Stream( atStreamStart, varUnsignedShort, count * sizeof( UnsignedShort ), (void **)&outUnsignedShort );
	var = varUnsignedShort;
	stream = streamUnsignedShort;
	out = outUnsignedShort;
	for ( i = 0; i < count; ++i )
	{
		varUnsignedShort = var;
		streamUnsignedShort = stream;
		outUnsignedShort = out;
		Save_UnsignedShort( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_ScriptString( bool atStreamStart )
{
	Save_Stream( atStreamStart, varScriptString, sizeof( ScriptString ), (void **)&outScriptString );
	Save_ScriptStringCustom( varScriptString, outScriptString );
}

void Save_ScriptStringArray( bool atStreamStart, int count )
{
	ScriptString *var;
	ScriptString *stream;
	ScriptString *out;
	int i;

	Save_Stream( atStreamStart, varScriptString, count * sizeof( ScriptString ), (void **)&outScriptString );
	var = varScriptString;
	stream = streamScriptString;
	out = outScriptString;
	for ( i = 0; i < count; ++i )
	{
		varScriptString = var;
		streamScriptString = stream;
		outScriptString = out;
		Save_ScriptString( false );
		++var;
		++stream;
		++out;
	}
}

static ConstChar *AllocSave_ConstChar()
{
	return reinterpret_cast< ConstChar * >( DB_AllocStreamPos( 0 ) );
}

void Save_ConstCharArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varConstChar, count * sizeof( ConstChar ), (void **)&outConstChar );
}

void Save_TempString( bool atStreamStart )
{
	Save_Stream( atStreamStart, varTempString, sizeof( TempString ), (void **)&outTempString );
	if ( *varTempString )
	{
		*outTempString = reinterpret_cast< ConstChar * >( DB_FindStreamData( *varTempString ) );
		assert( *outTempString != reinterpret_cast< ConstChar * >( 0xFFFFFFFF ) );
		if ( !*outTempString )
		{
			*outTempString = AllocSave_ConstChar();
			varConstChar = *varTempString;
			streamConstChar = *outTempString;
			DB_AddStreamPointer( *varTempString, *outTempString );
			*outTempString = reinterpret_cast< ConstChar * >( 0xFFFFFFFF );
			Save_ConstCharArray( true, strlen( *varTempString ) + 1 );
		}
	}
}

static void Save_PackedUnitVec( bool atStreamStart )
{
	varuint = &varPackedUnitVec->packed;
	streamuint = &streamPackedUnitVec->packed;
	outuint = &outPackedUnitVec->packed;
	Save_uint( atStreamStart );
}

void Save_TempStringArray( bool atStreamStart, int count )
{
	TempString *var;
	TempString *stream;
	TempString *out;
	int i;

	Save_Stream( atStreamStart, varTempString, count * sizeof( TempString ), (void **)&outTempString );
	var = varTempString;
	stream = streamTempString;
	out = outTempString;
	for ( i = 0; i < count; ++i )
	{
		varTempString = var;
		streamTempString = stream;
		outTempString = out;
		Save_TempString( false );
		++var;
		++stream;
		++out;
	}
}

void Save_XString( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXString, sizeof( XString ), (void **)&outXString );
	if ( *varXString )
	{
		*outXString = reinterpret_cast< ConstChar * >( DB_FindStreamData( *varXString ) );
		assert( *outXString != reinterpret_cast< ConstChar * >( 0xFFFFFFFF ) );
		if ( !*outXString )
		{
			*outXString = AllocSave_ConstChar();
			varConstChar = *varXString;
			streamConstChar = *outXString;
			DB_AddStreamPointer( *varXString, *outXString );
			*outXString = reinterpret_cast< ConstChar * >( 0xFFFFFFFF );
			Save_ConstCharArray( true, strlen( *varXString ) + 1 );
		}
	}
}

void Save_XStringArray( bool atStreamStart, int count )
{
	XString *var;
	XString *stream;
	XString *out;
	int i;

	Save_Stream( atStreamStart, varXString, count * sizeof( XString ), (void **)&outXString );
	var = varXString;
	stream = streamXString;
	out = outXString;
	for ( i = 0; i < count; ++i )
	{
		varXString = var;
		streamXString = stream;
		outXString = out;
		Save_XString( false );
		++var;
		++stream;
		++out;
	}
}

static XString *AllocSave_XString()
{
	return reinterpret_cast< XString * >( DB_AllocStreamPos( 3 ) );
}

void Save_XStringPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXStringPtr, sizeof( XString * ), (void **)&outXStringPtr );
	if ( *varXStringPtr )
	{
		*outXStringPtr = reinterpret_cast< XString * >( DB_FindStreamData( *varXStringPtr ) );
		assert( *outXStringPtr != reinterpret_cast< XString * >( 0xFFFFFFFF ) );
		if ( !*outXStringPtr )
		{
			*outXStringPtr = AllocSave_XString();
			varXString = *varXStringPtr;
			streamXString = *outXStringPtr;
			DB_AddStreamPointer( *varXStringPtr, *outXStringPtr );
			*outXStringPtr = reinterpret_cast< XString * >( 0xFFFFFFFF );
			Save_XString( true );
		}
	}
}

static TempString *AllocSave_TempString()
{
	return reinterpret_cast< TempString * >( DB_AllocStreamPos( 3 ) );
}

void Save_ScriptStringList( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_STRING, varScriptStringList );
	Save_Stream( atStreamStart, varScriptStringList, sizeof( ScriptStringList ), (void **)&outScriptStringList );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varint = &varScriptStringList->count;
	streamint = &streamScriptStringList->count;
	outint = &outScriptStringList->count;
	Save_int( false );
	if ( varScriptStringList->strings )
	{
		assert( !DB_FindStreamData( varScriptStringList->strings ) );
		outScriptStringList->strings = AllocSave_TempString();
		varTempString = varScriptStringList->strings;
		streamTempString = outScriptStringList->strings;
		DB_AddStreamPointer( varScriptStringList->strings, outScriptStringList->strings );
		outScriptStringList->strings = reinterpret_cast< const char * * >( 0xFFFFFFFF );
		Save_TempStringArray( true, varScriptStringList->count );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_complex_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcomplex_t, sizeof( complex_t ), (void **)&outcomplex_t );
	varfloat = &varcomplex_t->real;
	streamfloat = &streamcomplex_t->real;
	outfloat = &outcomplex_t->real;
	Save_float( false );
	varfloat = &varcomplex_t->imag;
	streamfloat = &streamcomplex_t->imag;
	outfloat = &outcomplex_t->imag;
	Save_float( false );
}

void Save_complex_tArray( bool atStreamStart, int count )
{
	complex_t *var;
	complex_t *stream;
	complex_t *out;
	int i;

	Save_Stream( atStreamStart, varcomplex_t, count * sizeof( complex_t ), (void **)&outcomplex_t );
	var = varcomplex_t;
	stream = streamcomplex_t;
	out = outcomplex_t;
	for ( i = 0; i < count; ++i )
	{
		varcomplex_t = var;
		streamcomplex_t = stream;
		outcomplex_t = out;
		Save_complex_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_dmaterial_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, vardmaterial_t, sizeof( dmaterial_t ), (void **)&outdmaterial_t );
	varint = &vardmaterial_t->surfaceFlags;
	streamint = &streamdmaterial_t->surfaceFlags;
	outint = &outdmaterial_t->surfaceFlags;
	Save_int( false );
	varint = &vardmaterial_t->contentFlags;
	streamint = &streamdmaterial_t->contentFlags;
	outint = &outdmaterial_t->contentFlags;
	Save_int( false );
}

void Save_dmaterial_tArray( bool atStreamStart, int count )
{
	dmaterial_t *var;
	dmaterial_t *stream;
	dmaterial_t *out;
	int i;

	Save_Stream( atStreamStart, vardmaterial_t, count * sizeof( dmaterial_t ), (void **)&outdmaterial_t );
	var = vardmaterial_t;
	stream = streamdmaterial_t;
	out = outdmaterial_t;
	for ( i = 0; i < count; ++i )
	{
		vardmaterial_t = var;
		streamdmaterial_t = stream;
		outdmaterial_t = out;
		Save_dmaterial_t( false );
		++var;
		++stream;
		++out;
	}
}

void Mark_shared_vec3_tArray( bool atStreamStart, int count )
{
	int i;

	Mark_Stream( atStreamStart, varshared_vec3_t, count * sizeof( shared_vec3_t ) );
	for ( i = 0; i < count; ++i )
	{
		DB_AddStreamData( &varshared_vec3_t[i], 0xFFFFFFFF );
	}
}

static void Mark_ScriptString( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varScriptString, sizeof( ScriptString ) );
	Mark_ScriptStringCustom( varScriptString );
}

void Mark_ScriptStringArray( bool atStreamStart, int count )
{
	ScriptString *var;
	int i;

	Mark_Stream( atStreamStart, varScriptString, count * sizeof( ScriptString ) );
	var = varScriptString;
	for ( i = 0; i < count; ++i )
	{
		varScriptString = var;
		Mark_ScriptString( false );
		++var;
	}
}

static void Mark_ConstCharArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varConstChar, count * sizeof( ConstChar ) );
}

void Mark_TempString( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varTempString, sizeof( TempString ) );
	DB_ReuseXString( varTempString );
	if ( *varTempString )
	{
		if ( !DB_FindStreamData( *varTempString ) )
		{
			varConstChar = *varTempString;
			DB_AddStreamData( *varTempString, 0xFFFFFFFF );
			Mark_ConstCharArray( true, strlen( *varTempString ) + 1 );
		}
	}
}

void Mark_TempStringArray( bool atStreamStart, int count )
{
	TempString *var;
	int i;

	Mark_Stream( atStreamStart, varTempString, count * sizeof( TempString ) );
	var = varTempString;
	for ( i = 0; i < count; ++i )
	{
		varTempString = var;
		Mark_TempString( false );
		++var;
	}
}

static void Mark_ScriptStringList( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varScriptStringList, sizeof( ScriptStringList ) );
	if ( varScriptStringList->strings )
	{
		varTempString = varScriptStringList->strings;
		DB_AddStreamData( varScriptStringList->strings, 0xFFFFFFFF );
		Mark_TempStringArray( true, varScriptStringList->count );
	}
}

void Mark_XString( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXString, sizeof( XString ) );
	DB_ReuseXString( varXString );
	if ( *varXString )
	{
		if ( !DB_FindStreamData( *varXString ) )
		{
			varConstChar = *varXString;
			DB_AddStreamData( *varXString, 0xFFFFFFFF );
			Mark_ConstCharArray( true, strlen( *varXString ) + 1 );
		}
	}
}

static void Mark_MaterialInfo( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMaterialInfo, sizeof( MaterialInfo ) );
	varXString = &varMaterialInfo->name;
	Mark_XString( false );
}

void Mark_XStringArray( bool atStreamStart, int count )
{
	XString *var;
	int i;

	Mark_Stream( atStreamStart, varXString, count * sizeof( XString ) );
	var = varXString;
	for ( i = 0; i < count; ++i )
	{
		varXString = var;
		Mark_XString( false );
		++var;
	}
}

void Mark_XStringPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXStringPtr, sizeof( XString * ) );
	if ( *varXStringPtr )
	{
		if ( !DB_FindStreamData( *varXStringPtr ) )
		{
			varXString = *varXStringPtr;
			DB_AddStreamData( *varXStringPtr, 0xFFFFFFFF );
			Mark_XString( true );
		}
	}
}

void Save_PackedTexCoords( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPackedTexCoords, sizeof( PackedTexCoords ), (void **)&outPackedTexCoords );
	varuint = reinterpret_cast< uint * >( varPackedTexCoords );
	streamuint = reinterpret_cast< uint * >( streamPackedTexCoords );
	outuint = reinterpret_cast< uint * >( outPackedTexCoords );
	Save_uint( false );
}

void Save_MaterialInfo( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMaterialInfo, sizeof( MaterialInfo ), (void **)&outMaterialInfo );
	varXString = &varMaterialInfo->name;
	streamXString = &streamMaterialInfo->name;
	outXString = &outMaterialInfo->name;
	Save_XString( false );
	varuint32_t = &varMaterialInfo->surfaceTypeBits;
	streamuint32_t = &streamMaterialInfo->surfaceTypeBits;
	outuint32_t = &outMaterialInfo->surfaceTypeBits;
	Save_uint32_t( false );
	varuint32_t = &varMaterialInfo->layeredSurfaceTypes;
	streamuint32_t = &streamMaterialInfo->layeredSurfaceTypes;
	outuint32_t = &outMaterialInfo->layeredSurfaceTypes;
	Save_uint32_t( false );
}

void Save_GfxWorldVertex( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldVertex, sizeof( GfxWorldVertex ), (void **)&outGfxWorldVertex );
	varvec3_t = &varGfxWorldVertex->xyz;
	streamvec3_t = &streamGfxWorldVertex->xyz;
	outvec3_t = &outGfxWorldVertex->xyz;
	Save_vec3_t( false );
	varfloat = &varGfxWorldVertex->binormalSign;
	streamfloat = &streamGfxWorldVertex->binormalSign;
	outfloat = &outGfxWorldVertex->binormalSign;
	Save_float( false );
	varvec2_t = &varGfxWorldVertex->texCoord;
	streamvec2_t = &streamGfxWorldVertex->texCoord;
	outvec2_t = &outGfxWorldVertex->texCoord;
	Save_vec2_t( false );
	varvec2_t = &varGfxWorldVertex->lmapCoord;
	streamvec2_t = &streamGfxWorldVertex->lmapCoord;
	outvec2_t = &outGfxWorldVertex->lmapCoord;
	Save_vec2_t( false );
	varPackedUnitVec = &varGfxWorldVertex->normal;
	streamPackedUnitVec = &streamGfxWorldVertex->normal;
	outPackedUnitVec = &outGfxWorldVertex->normal;
	Save_PackedUnitVec( false );
	varPackedUnitVec = &varGfxWorldVertex->tangent;
	streamPackedUnitVec = &streamGfxWorldVertex->tangent;
	outPackedUnitVec = &outGfxWorldVertex->tangent;
	Save_PackedUnitVec( false );
}

static void Save_GfxWorldVertex0( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxWorldVertex0, sizeof( GfxWorldVertex0 ), (void **)&outGfxWorldVertex0 );
	varGfxWorldVertex = varGfxWorldVertex0;
	streamGfxWorldVertex = streamGfxWorldVertex0;
	outGfxWorldVertex = outGfxWorldVertex0;
	Save_GfxWorldVertex( false );
}

void Save_GfxWorldVertex0Array( bool atStreamStart, int count )
{
	GfxWorldVertex0 *var;
	GfxWorldVertex0 *stream;
	GfxWorldVertex0 *out;
	int i;

	Save_Stream( atStreamStart, varGfxWorldVertex0, count * sizeof( GfxWorldVertex0 ), (void **)&outGfxWorldVertex0 );
	var = varGfxWorldVertex0;
	stream = streamGfxWorldVertex0;
	out = outGfxWorldVertex0;
	for ( i = 0; i < count; ++i )
	{
		varGfxWorldVertex0 = var;
		streamGfxWorldVertex0 = stream;
		outGfxWorldVertex0 = out;
		Save_GfxWorldVertex0( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxPackedVertex( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPackedVertex, sizeof( GfxPackedVertex ), (void **)&outGfxPackedVertex );
	varvec3_t = &varGfxPackedVertex->xyz;
	streamvec3_t = &streamGfxPackedVertex->xyz;
	outvec3_t = &outGfxPackedVertex->xyz;
	Save_vec3_t( false );
	varfloat = &varGfxPackedVertex->binormalSign;
	streamfloat = &streamGfxPackedVertex->binormalSign;
	outfloat = &outGfxPackedVertex->binormalSign;
	Save_float( false );
	varPackedTexCoords = &varGfxPackedVertex->texCoord;
	streamPackedTexCoords = &streamGfxPackedVertex->texCoord;
	outPackedTexCoords = &outGfxPackedVertex->texCoord;
	Save_PackedTexCoords( false );
	varPackedUnitVec = &varGfxPackedVertex->normal;
	streamPackedUnitVec = &streamGfxPackedVertex->normal;
	outPackedUnitVec = &outGfxPackedVertex->normal;
	Save_PackedUnitVec( false );
	varPackedUnitVec = &varGfxPackedVertex->tangent;
	streamPackedUnitVec = &streamGfxPackedVertex->tangent;
	outPackedUnitVec = &outGfxPackedVertex->tangent;
	Save_PackedUnitVec( false );
}

static void Save_GfxPackedVertex0( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPackedVertex0, sizeof( GfxPackedVertex0 ), (void **)&outGfxPackedVertex0 );
	varGfxPackedVertex = varGfxPackedVertex0;
	streamGfxPackedVertex = streamGfxPackedVertex0;
	outGfxPackedVertex = outGfxPackedVertex0;
	Save_GfxPackedVertex( false );
}

void Save_GfxPackedVertex0Array( bool atStreamStart, int count )
{
	GfxPackedVertex0 *var;
	GfxPackedVertex0 *stream;
	GfxPackedVertex0 *out;
	int i;

	Save_Stream( atStreamStart, varGfxPackedVertex0, count * sizeof( GfxPackedVertex0 ), (void **)&outGfxPackedVertex0 );
	var = varGfxPackedVertex0;
	stream = streamGfxPackedVertex0;
	out = outGfxPackedVertex0;
	for ( i = 0; i < count; ++i )
	{
		varGfxPackedVertex0 = var;
		streamGfxPackedVertex0 = stream;
		outGfxPackedVertex0 = out;
		Save_GfxPackedVertex0( false );
		++var;
		++stream;
		++out;
	}
}

void Save_GfxPlacement( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPlacement, sizeof( GfxPlacement ), (void **)&outGfxPlacement );
	varvec4_t = &varGfxPlacement->quat;
	streamvec4_t = &streamGfxPlacement->quat;
	outvec4_t = &outGfxPlacement->quat;
	Save_vec4_t( false );
	varvec3_t = &varGfxPlacement->origin;
	streamvec3_t = &streamGfxPlacement->origin;
	outvec3_t = &outGfxPlacement->origin;
	Save_vec3_t( false );
}

void Save_GfxPackedPlacement( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxPackedPlacement, sizeof( GfxScaledPlacement ), (void **)&outGfxPackedPlacement );
	varvec3_t = &varGfxPackedPlacement->origin;
	streamvec3_t = &streamGfxPackedPlacement->origin;
	outvec3_t = &outGfxPackedPlacement->origin;
	Save_vec3_t( false );
	varvec3_t = varGfxPackedPlacement->axis;
	streamvec3_t = streamGfxPackedPlacement->axis;
	outvec3_t = outGfxPackedPlacement->axis;
	Save_vec3_tArray( false, 3 );
	varfloat = &varGfxPackedPlacement->scale;
	streamfloat = &streamGfxPackedPlacement->scale;
	outfloat = &outGfxPackedPlacement->scale;
	Save_float( false );
}

void Save_GfxBrushModel( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGfxBrushModel, sizeof( GfxBrushModel ), (void **)&outGfxBrushModel );
	varvec3_t = varGfxBrushModel->bounds;
	streamvec3_t = streamGfxBrushModel->bounds;
	outvec3_t = outGfxBrushModel->bounds;
	Save_vec3_tArray( false, 2 );
	varuint = &varGfxBrushModel->surfaceCount;
	streamuint = &streamGfxBrushModel->surfaceCount;
	outuint = &outGfxBrushModel->surfaceCount;
	Save_uint( false );
	varuint = &varGfxBrushModel->startSurfIndex;
	streamuint = &streamGfxBrushModel->startSurfIndex;
	outuint = &outGfxBrushModel->startSurfIndex;
	Save_uint( false );
}

void Save_GfxBrushModelArray( bool atStreamStart, int count )
{
	GfxBrushModel *var;
	GfxBrushModel *stream;
	GfxBrushModel *out;
	int i;

	Save_Stream( atStreamStart, varGfxBrushModel, count * sizeof( GfxBrushModel ), (void **)&outGfxBrushModel );
	var = varGfxBrushModel;
	stream = streamGfxBrushModel;
	out = outGfxBrushModel;
	for ( i = 0; i < count; ++i )
	{
		varGfxBrushModel = var;
		streamGfxBrushModel = stream;
		outGfxBrushModel = out;
		Save_GfxBrushModel( false );
		++var;
		++stream;
		++out;
	}
}

static byte *AllocSave_byte()
{
	return reinterpret_cast< byte * >( DB_AllocStreamPos( 0 ) );
}

void Save_byteArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varbyte, count * sizeof( byte ), (void **)&outbyte );
}

static ushort *AllocSave_ushort()
{
	return reinterpret_cast< ushort * >( DB_AllocStreamPos( 1 ) );
}

static ByteVec *AllocSave_ByteVec()
{
	return reinterpret_cast< ByteVec * >( DB_AllocStreamPos( 0 ) );
}

void Save_ByteVecArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varByteVec, count * sizeof( ByteVec ), (void **)&outByteVec );
}

static void Mark_ushortArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varushort, count * sizeof( ushort ) );
}

static void Mark_UnsignedShortArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varUnsignedShort, count * sizeof( UnsignedShort ) );
}

static void Mark_XQuat2Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varXQuat2, count * sizeof( XQuat2 ) );
}

static void Mark_XQuat2( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXQuat2, sizeof( XQuat2 ) );
}

static void Mark_ByteVecArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varByteVec, count * sizeof( ByteVec ) );
}

static void Mark_vec3_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varvec3_t, sizeof( vec3_t ) );
}

static unsigned int *AllocSave_DWORD()
{
	return reinterpret_cast< unsigned int * >( DB_AllocStreamPos( 3 ) );
}

static float *AllocSave_float()
{
	return reinterpret_cast< float * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_DWORDArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varDWORD, count * sizeof( unsigned int ) );
}

static void Mark_floatArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varfloat, count * sizeof( float ) );
}

static GfxPackedVertex0 *AllocSave_GfxPackedVertex0()
{
	return reinterpret_cast< GfxPackedVertex0 * >( DB_AllocStreamPos( 15 ) );
}

static void Mark_GfxPackedVertex0Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxPackedVertex0, count * sizeof( GfxPackedVertex0 ) );
}

static shared_vec3_t *AllocSave_shared_vec3_t()
{
	return reinterpret_cast< shared_vec3_t * >( DB_AllocStreamPos( 3 ) );
}

static vec3_t *AllocSave_vec3_t()
{
	return reinterpret_cast< vec3_t * >( DB_AllocStreamPos( 3 ) );
}

static GfxWorldVertex0 *AllocSave_GfxWorldVertex0()
{
	return reinterpret_cast< GfxWorldVertex0 * >( DB_AllocStreamPos( 3 ) );
}

static vec4_t *AllocSave_vec4_t()
{
	return reinterpret_cast< vec4_t * >( DB_AllocStreamPos( 3 ) );
}

static unsigned char *AllocSave_raw_byte16()
{
	return reinterpret_cast< unsigned char * >( DB_AllocStreamPos( 15 ) );
}

static void Save_raw_byte16Array( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_byte16, count * sizeof( unsigned char ), (void **)&outraw_byte16 );
}

static unsigned int *AllocSave_raw_uint()
{
	return reinterpret_cast< unsigned int * >( DB_AllocStreamPos( 3 ) );
}

static void Save_raw_uintArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_uint, count * sizeof( unsigned int ), (void **)&outraw_uint );
}

static void Mark_vec3_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varvec3_t, count * sizeof( vec3_t ) );
}

static void Mark_GfxWorldVertex0Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxWorldVertex0, count * sizeof( GfxWorldVertex0 ) );
}

static void Mark_vec4_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varvec4_t, count * sizeof( vec4_t ) );
}

static void Mark_raw_byte16Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_byte16, count * sizeof( unsigned char ) );
}

static void Mark_raw_uintArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_uint, count * sizeof( unsigned int ) );
}

static char *AllocSave_char()
{
	return reinterpret_cast< char * >( DB_AllocStreamPos( 0 ) );
}

void Save_charArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varchar, count * sizeof( char ), (void **)&outchar );
}

static void Mark_charArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varchar, count * sizeof( char ) );
}

static void Mark_shared_vec3_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varshared_vec3_t, sizeof( shared_vec3_t ) );
}

static void Save_char( bool atStreamStart )
{
	Save_Stream( atStreamStart, varchar, sizeof( char ), (void **)&outchar );
}

static void Mark_char( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varchar, sizeof( char ) );
}

static void Save_byte( bool atStreamStart )
{
	Save_Stream( atStreamStart, varbyte, sizeof( byte ), (void **)&outbyte );
}

static void Mark_byte( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varbyte, sizeof( byte ) );
}

static void Save_ConstChar( bool atStreamStart )
{
	Save_Stream( atStreamStart, varConstChar, sizeof( ConstChar ), (void **)&outConstChar );
}

static void Mark_ConstChar( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varConstChar, sizeof( ConstChar ) );
}

static int *AllocSave_int()
{
	return reinterpret_cast< int * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_int( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varint, sizeof( int ) );
}

static void Mark_intArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varint, count * sizeof( int ) );
}

static unsigned int *AllocSave_unsigned()
{
	return reinterpret_cast< unsigned int * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_unsigned( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varunsigned, sizeof( unsigned int ) );
}

static void Mark_unsignedArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varunsigned, count * sizeof( unsigned int ) );
}

static void Mark_DWORD( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varDWORD, sizeof( unsigned int ) );
}

static uint *AllocSave_uint()
{
	return reinterpret_cast< uint * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_uint( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varuint, sizeof( uint ) );
}

static void Mark_uintArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varuint, count * sizeof( uint ) );
}

static uint32_t *AllocSave_uint32_t()
{
	return reinterpret_cast< uint32_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_uint32_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varuint32_t, sizeof( uint32_t ) );
}

static void Mark_uint32_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varuint32_t, count * sizeof( uint32_t ) );
}

static unsigned char *AllocSave_raw_byte()
{
	return reinterpret_cast< unsigned char * >( DB_AllocStreamPos( 0 ) );
}

static void Save_raw_byteArray( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_byte, count * sizeof( unsigned char ), (void **)&outraw_byte );
}

static void Mark_raw_byteArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_byte, count * sizeof( unsigned char ) );
}

static unsigned int *AllocSave_raw_uint128()
{
	return reinterpret_cast< unsigned int * >( DB_AllocStreamPos( 127 ) );
}

static void Save_raw_uint128Array( bool atStreamStart, int count )
{
	Save_Stream( atStreamStart, varraw_uint128, count * sizeof( unsigned int ), (void **)&outraw_uint128 );
}

static void Mark_raw_uint128Array( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varraw_uint128, count * sizeof( unsigned int ) );
}

static void Mark_float( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varfloat, sizeof( float ) );
}

static vec2_t *AllocSave_vec2_t()
{
	return reinterpret_cast< vec2_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_vec2_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varvec2_t, count * sizeof( vec2_t ) );
}

static short *AllocSave_short()
{
	return reinterpret_cast< short * >( DB_AllocStreamPos( 1 ) );
}

static void Mark_short( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varshort, sizeof( short ) );
}

static void Mark_shortArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varshort, count * sizeof( short ) );
}

static int16_t *AllocSave_int16_t()
{
	return reinterpret_cast< int16_t * >( DB_AllocStreamPos( 1 ) );
}

static void Mark_int16_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varint16_t, sizeof( int16_t ) );
}

static void Mark_int16_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varint16_t, count * sizeof( int16_t ) );
}

static void Mark_ushort( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varushort, sizeof( ushort ) );
}

static XQuat2 *AllocSave_XQuat2()
{
	return reinterpret_cast< XQuat2 * >( DB_AllocStreamPos( 1 ) );
}

static UnsignedShort *AllocSave_UnsignedShort()
{
	return reinterpret_cast< UnsignedShort * >( DB_AllocStreamPos( 1 ) );
}

static void Mark_UnsignedShort( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varUnsignedShort, sizeof( UnsignedShort ) );
}

static void Save_ByteVec( bool atStreamStart )
{
	Save_Stream( atStreamStart, varByteVec, sizeof( ByteVec ), (void **)&outByteVec );
}

static void Mark_ByteVec( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varByteVec, sizeof( ByteVec ) );
}

static ScriptString *AllocSave_ScriptString()
{
	return reinterpret_cast< ScriptString * >( DB_AllocStreamPos( 1 ) );
}

static XString * *AllocSave_XStringPtr()
{
	return reinterpret_cast< XString * * >( DB_AllocStreamPos( 3 ) );
}

static ScriptStringList *AllocSave_ScriptStringList()
{
	return reinterpret_cast< ScriptStringList * >( DB_AllocStreamPos( 3 ) );
}

static complex_t *AllocSave_complex_t()
{
	return reinterpret_cast< complex_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_complex_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varcomplex_t, count * sizeof( complex_t ) );
}

static dmaterial_t *AllocSave_dmaterial_t()
{
	return reinterpret_cast< dmaterial_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_dmaterial_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, vardmaterial_t, count * sizeof( dmaterial_t ) );
}

static MaterialInfo *AllocSave_MaterialInfo()
{
	return reinterpret_cast< MaterialInfo * >( DB_AllocStreamPos( 3 ) );
}

static uint16_t *AllocSave_uint16_t()
{
	return reinterpret_cast< uint16_t * >( DB_AllocStreamPos( 1 ) );
}

static void Mark_uint16_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varuint16_t, sizeof( uint16_t ) );
}

static void Mark_uint16_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varuint16_t, count * sizeof( uint16_t ) );
}

static GfxWorldVertex *AllocSave_GfxWorldVertex()
{
	return reinterpret_cast< GfxWorldVertex * >( DB_AllocStreamPos( 3 ) );
}

static GfxPackedVertex *AllocSave_GfxPackedVertex()
{
	return reinterpret_cast< GfxPackedVertex * >( DB_AllocStreamPos( 3 ) );
}

static GfxPlacement *AllocSave_GfxPlacement()
{
	return reinterpret_cast< GfxPlacement * >( DB_AllocStreamPos( 3 ) );
}

static GfxScaledPlacement *AllocSave_GfxPackedPlacement()
{
	return reinterpret_cast< GfxScaledPlacement * >( DB_AllocStreamPos( 3 ) );
}

static GfxBrushModel *AllocSave_GfxBrushModel()
{
	return reinterpret_cast< GfxBrushModel * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_GfxBrushModelArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varGfxBrushModel, count * sizeof( GfxBrushModel ) );
}

#endif
