/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef BG_WEAPONS_SAVE_XENON_DB_H
#define BG_WEAPONS_SAVE_XENON_DB_H
int *varWeapAccuracyType;
int *streamWeapAccuracyType;
int *outWeapAccuracyType;
int *varweapAnimFiles_t;
int *streamweapAnimFiles_t;
int *outweapAnimFiles_t;
int *varweapPositionAnimNum_t;
int *streamweapPositionAnimNum_t;
int *outweapPositionAnimNum_t;
void *varweaponAltModel_t;
void *streamweaponAltModel_t;
void *outweaponAltModel_t;
flameTable * *varflameTablePtr;
flameTable * *streamflameTablePtr;
flameTable * *outflameTablePtr;
void Save_weapType_tEndian( weapType_t *var, weapType_t *out );
weapType_t *varweapType_t;
weapType_t *streamweapType_t;
weapType_t *outweapType_t;
void Save_weapClass_tEndian( weapClass_t *var, weapClass_t *out );
weapClass_t *varweapClass_t;
weapClass_t *streamweapClass_t;
weapClass_t *outweapClass_t;
void Save_PenetrateTypeEndian( PenetrateType *var, PenetrateType *out );
PenetrateType *varPenetrateType;
PenetrateType *streamPenetrateType;
PenetrateType *outPenetrateType;
void Save_ImpactTypeEndian( ImpactType *var, ImpactType *out );
ImpactType *varImpactType;
ImpactType *streamImpactType;
ImpactType *outImpactType;
void Save_weapInventoryType_tEndian( weapInventoryType_t *var, weapInventoryType_t *out );
weapInventoryType_t *varweapInventoryType_t;
weapInventoryType_t *streamweapInventoryType_t;
weapInventoryType_t *outweapInventoryType_t;
void Save_weapFireType_tEndian( weapFireType_t *var, weapFireType_t *out );
weapFireType_t *varweapFireType_t;
weapFireType_t *streamweapFireType_t;
weapFireType_t *outweapFireType_t;
void Save_weapClipType_tEndian( weapClipType_t *var, weapClipType_t *out );
weapClipType_t *varweapClipType_t;
weapClipType_t *streamweapClipType_t;
weapClipType_t *outweapClipType_t;
void Save_OffhandClassEndian( OffhandClass *var, OffhandClass *out );
OffhandClass *varOffhandClass;
OffhandClass *streamOffhandClass;
OffhandClass *outOffhandClass;
void Save_weapStance_tEndian( weapStance_t *var, weapStance_t *out );
weapStance_t *varweapStance_t;
weapStance_t *streamweapStance_t;
weapStance_t *outweapStance_t;
void Save_activeReticleType_tEndian( activeReticleType_t *var, activeReticleType_t *out );
activeReticleType_t *varactiveReticleType_t;
activeReticleType_t *streamactiveReticleType_t;
activeReticleType_t *outactiveReticleType_t;
void Save_weaponIconRatioType_tEndian( weaponIconRatioType_t *var, weaponIconRatioType_t *out );
weaponIconRatioType_t *varweaponIconRatioType_t;
weaponIconRatioType_t *streamweaponIconRatioType_t;
weaponIconRatioType_t *outweaponIconRatioType_t;
void Save_ammoCounterClipType_tEndian( ammoCounterClipType_t *var, ammoCounterClipType_t *out );
ammoCounterClipType_t *varammoCounterClipType_t;
ammoCounterClipType_t *streamammoCounterClipType_t;
ammoCounterClipType_t *outammoCounterClipType_t;
void Save_weapOverlayReticle_tEndian( weapOverlayReticle_t *var, weapOverlayReticle_t *out );
weapOverlayReticle_t *varweapOverlayReticle_t;
weapOverlayReticle_t *streamweapOverlayReticle_t;
weapOverlayReticle_t *outweapOverlayReticle_t;
void Save_WeapOverlayInteface_tEndian( WeapOverlayInteface_t *var, WeapOverlayInteface_t *out );
WeapOverlayInteface_t *varWeapOverlayInteface_t;
WeapOverlayInteface_t *streamWeapOverlayInteface_t;
WeapOverlayInteface_t *outWeapOverlayInteface_t;
void Save_weapProjExposion_tEndian( weapProjExposion_t *var, weapProjExposion_t *out );
weapProjExposion_t *varweapProjExposion_t;
weapProjExposion_t *streamweapProjExposion_t;
weapProjExposion_t *outweapProjExposion_t;
void Save_WeapStickinessTypeEndian( WeapStickinessType *var, WeapStickinessType *out );
WeapStickinessType *varWeapStickinessType;
WeapStickinessType *streamWeapStickinessType;
WeapStickinessType *outWeapStickinessType;
void Save_guidedMissileType_tEndian( guidedMissileType_t *var, guidedMissileType_t *out );
guidedMissileType_t *varguidedMissileType_t;
guidedMissileType_t *streamguidedMissileType_t;
guidedMissileType_t *outguidedMissileType_t;
flameTable *varflameTable;
flameTable *streamflameTable;
flameTable *outflameTable;
WeaponDef *varWeaponDef;
WeaponDef *streamWeaponDef;
WeaponDef *outWeaponDef;
WeaponDef * *varWeaponDefPtr;
WeaponDef * *streamWeaponDefPtr;
WeaponDef * *outWeaponDefPtr;

static weapType_t *AllocSave_weapType_t();
static void Save_weapType_t( bool atStreamStart );
static void Mark_weapType_t( bool atStreamStart );
static void Mark_weapType_tArray( bool atStreamStart, int count );
static weapClass_t *AllocSave_weapClass_t();
static void Save_weapClass_t( bool atStreamStart );
static void Mark_weapClass_t( bool atStreamStart );
static void Mark_weapClass_tArray( bool atStreamStart, int count );
static PenetrateType *AllocSave_PenetrateType();
static void Save_PenetrateType( bool atStreamStart );
static void Mark_PenetrateType( bool atStreamStart );
static void Mark_PenetrateTypeArray( bool atStreamStart, int count );
static ImpactType *AllocSave_ImpactType();
static void Save_ImpactType( bool atStreamStart );
static void Mark_ImpactType( bool atStreamStart );
static void Mark_ImpactTypeArray( bool atStreamStart, int count );
static weapInventoryType_t *AllocSave_weapInventoryType_t();
static void Save_weapInventoryType_t( bool atStreamStart );
static void Mark_weapInventoryType_t( bool atStreamStart );
static void Mark_weapInventoryType_tArray( bool atStreamStart, int count );
static weapFireType_t *AllocSave_weapFireType_t();
static void Save_weapFireType_t( bool atStreamStart );
static void Mark_weapFireType_t( bool atStreamStart );
static void Mark_weapFireType_tArray( bool atStreamStart, int count );
static weapClipType_t *AllocSave_weapClipType_t();
static void Save_weapClipType_t( bool atStreamStart );
static void Mark_weapClipType_t( bool atStreamStart );
static void Mark_weapClipType_tArray( bool atStreamStart, int count );
static OffhandClass *AllocSave_OffhandClass();
static void Save_OffhandClass( bool atStreamStart );
static void Mark_OffhandClass( bool atStreamStart );
static void Mark_OffhandClassArray( bool atStreamStart, int count );
static weapStance_t *AllocSave_weapStance_t();
static void Save_weapStance_t( bool atStreamStart );
static void Mark_weapStance_t( bool atStreamStart );
static void Mark_weapStance_tArray( bool atStreamStart, int count );
static activeReticleType_t *AllocSave_activeReticleType_t();
static void Save_activeReticleType_t( bool atStreamStart );
static void Mark_activeReticleType_t( bool atStreamStart );
static void Mark_activeReticleType_tArray( bool atStreamStart, int count );
static weaponIconRatioType_t *AllocSave_weaponIconRatioType_t();
static void Save_weaponIconRatioType_t( bool atStreamStart );
static void Mark_weaponIconRatioType_t( bool atStreamStart );
static void Mark_weaponIconRatioType_tArray( bool atStreamStart, int count );
static ammoCounterClipType_t *AllocSave_ammoCounterClipType_t();
static void Save_ammoCounterClipType_t( bool atStreamStart );
static void Mark_ammoCounterClipType_t( bool atStreamStart );
static void Mark_ammoCounterClipType_tArray( bool atStreamStart, int count );
static weapOverlayReticle_t *AllocSave_weapOverlayReticle_t();
static void Save_weapOverlayReticle_t( bool atStreamStart );
static void Mark_weapOverlayReticle_t( bool atStreamStart );
static void Mark_weapOverlayReticle_tArray( bool atStreamStart, int count );
static WeapOverlayInteface_t *AllocSave_WeapOverlayInteface_t();
static void Save_WeapOverlayInteface_t( bool atStreamStart );
static void Mark_WeapOverlayInteface_t( bool atStreamStart );
static void Mark_WeapOverlayInteface_tArray( bool atStreamStart, int count );
static weapProjExposion_t *AllocSave_weapProjExposion_t();
static void Save_weapProjExposion_t( bool atStreamStart );
static void Mark_weapProjExposion_t( bool atStreamStart );
static void Mark_weapProjExposion_tArray( bool atStreamStart, int count );
static WeapStickinessType *AllocSave_WeapStickinessType();
static void Save_WeapStickinessType( bool atStreamStart );
static void Mark_WeapStickinessType( bool atStreamStart );
static void Mark_WeapStickinessTypeArray( bool atStreamStart, int count );
static guidedMissileType_t *AllocSave_guidedMissileType_t();
static void Save_guidedMissileType_t( bool atStreamStart );
static void Mark_guidedMissileType_t( bool atStreamStart );
static void Mark_guidedMissileType_tArray( bool atStreamStart, int count );
static flameTable *AllocSave_flameTable();
static WeaponDef *AllocSave_WeaponDef();
static WeaponDef * *AllocSave_WeaponDefPtr();

void Save_WeaponDef( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_WEAPON, varWeaponDef );
	Save_Stream( atStreamStart, varWeaponDef, sizeof( WeaponDef ), (void **)&outWeaponDef );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varWeaponDef->szInternalName;
	streamXString = &streamWeaponDef->szInternalName;
	outXString = &outWeaponDef->szInternalName;
	Save_XString( false );
	varXString = &varWeaponDef->szDisplayName;
	streamXString = &streamWeaponDef->szDisplayName;
	outXString = &outWeaponDef->szDisplayName;
	Save_XString( false );
	varXString = &varWeaponDef->szOverlayName;
	streamXString = &streamWeaponDef->szOverlayName;
	outXString = &outWeaponDef->szOverlayName;
	Save_XString( false );
	varXModelPtr = varWeaponDef->gunXModel;
	streamXModelPtr = streamWeaponDef->gunXModel;
	outXModelPtr = outWeaponDef->gunXModel;
	Save_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->handXModel;
	streamXModelPtr = &streamWeaponDef->handXModel;
	outXModelPtr = &outWeaponDef->handXModel;
	Save_XModelPtr( false );
	varXString = varWeaponDef->szXAnims;
	streamXString = streamWeaponDef->szXAnims;
	outXString = outWeaponDef->szXAnims;
	Save_XStringArray( false, 35 );
	varXString = &varWeaponDef->szModeName;
	streamXString = &streamWeaponDef->szModeName;
	outXString = &outWeaponDef->szModeName;
	Save_XString( false );
	varScriptString = varWeaponDef->hideTags;
	streamScriptString = streamWeaponDef->hideTags;
	outScriptString = outWeaponDef->hideTags;
	Save_ScriptStringArray( false, 8 );
	varScriptString = varWeaponDef->notetrackSoundMapKeys;
	streamScriptString = streamWeaponDef->notetrackSoundMapKeys;
	outScriptString = outWeaponDef->notetrackSoundMapKeys;
	Save_ScriptStringArray( false, 20 );
	varScriptString = varWeaponDef->notetrackSoundMapValues;
	streamScriptString = streamWeaponDef->notetrackSoundMapValues;
	outScriptString = outWeaponDef->notetrackSoundMapValues;
	Save_ScriptStringArray( false, 20 );
	varint = &varWeaponDef->playerAnimType;
	streamint = &streamWeaponDef->playerAnimType;
	outint = &outWeaponDef->playerAnimType;
	Save_int( false );
	varweapType_t = &varWeaponDef->weapType;
	streamweapType_t = &streamWeaponDef->weapType;
	outweapType_t = &outWeaponDef->weapType;
	Save_weapType_t( false );
	varweapClass_t = &varWeaponDef->weapClass;
	streamweapClass_t = &streamWeaponDef->weapClass;
	outweapClass_t = &outWeaponDef->weapClass;
	Save_weapClass_t( false );
	varPenetrateType = &varWeaponDef->penetrateType;
	streamPenetrateType = &streamWeaponDef->penetrateType;
	outPenetrateType = &outWeaponDef->penetrateType;
	Save_PenetrateType( false );
	varImpactType = &varWeaponDef->impactType;
	streamImpactType = &streamWeaponDef->impactType;
	outImpactType = &outWeaponDef->impactType;
	Save_ImpactType( false );
	varweapInventoryType_t = &varWeaponDef->inventoryType;
	streamweapInventoryType_t = &streamWeaponDef->inventoryType;
	outweapInventoryType_t = &outWeaponDef->inventoryType;
	Save_weapInventoryType_t( false );
	varweapFireType_t = &varWeaponDef->fireType;
	streamweapFireType_t = &streamWeaponDef->fireType;
	outweapFireType_t = &outWeaponDef->fireType;
	Save_weapFireType_t( false );
	varweapClipType_t = &varWeaponDef->clipType;
	streamweapClipType_t = &streamWeaponDef->clipType;
	outweapClipType_t = &outWeaponDef->clipType;
	Save_weapClipType_t( false );
	varint = &varWeaponDef->weaponField_160;
	streamint = &streamWeaponDef->weaponField_160;
	outint = &outWeaponDef->weaponField_160;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_164;
	streamfloat = &streamWeaponDef->weaponField_164;
	outfloat = &outWeaponDef->weaponField_164;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_168;
	streamfloat = &streamWeaponDef->weaponField_168;
	outfloat = &outWeaponDef->weaponField_168;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_16C;
	streamfloat = &streamWeaponDef->weaponField_16C;
	outfloat = &outWeaponDef->weaponField_16C;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_170 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_170 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_170 );
	Save_qboolean( false );
	varOffhandClass = &varWeaponDef->offhandClass;
	streamOffhandClass = &streamWeaponDef->offhandClass;
	outOffhandClass = &outWeaponDef->offhandClass;
	Save_OffhandClass( false );
	varweapStance_t = &varWeaponDef->stance;
	streamweapStance_t = &streamWeaponDef->stance;
	outweapStance_t = &outWeaponDef->stance;
	Save_weapStance_t( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_17C;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_17C;
	outFxEffectDefHandle = &outWeaponDef->weaponField_17C;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_180;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_180;
	outFxEffectDefHandle = &outWeaponDef->weaponField_180;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->pickupSound;
	streamsnd_alias_list_name = &streamWeaponDef->pickupSound;
	outsnd_alias_list_name = &outWeaponDef->pickupSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_188;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_188;
	outsnd_alias_list_name = &outWeaponDef->weaponField_188;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->ammoPickupSound;
	streamsnd_alias_list_name = &streamWeaponDef->ammoPickupSound;
	outsnd_alias_list_name = &outWeaponDef->ammoPickupSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_190;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_190;
	outsnd_alias_list_name = &outWeaponDef->weaponField_190;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_194;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_194;
	outsnd_alias_list_name = &outWeaponDef->weaponField_194;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_198;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_198;
	outsnd_alias_list_name = &outWeaponDef->weaponField_198;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_19C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_19C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_19C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1A0;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1A0;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1A0;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1A4;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1A4;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1A4;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1A8;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1A8;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1A8;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1AC;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1AC;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1AC;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1B0;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1B0;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1B0;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1B4;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1B4;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1B4;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1B8;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1B8;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1B8;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1BC;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1BC;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1BC;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->emptyFireSound;
	streamsnd_alias_list_name = &streamWeaponDef->emptyFireSound;
	outsnd_alias_list_name = &outWeaponDef->emptyFireSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1C4;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1C4;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1C4;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1C8;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1C8;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1C8;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1CC;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1CC;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1CC;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1D0;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1D0;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1D0;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1D4;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1D4;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1D4;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1D8;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1D8;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1D8;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1DC;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1DC;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1DC;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1E0;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1E0;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1E0;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1E4;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1E4;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1E4;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1E8;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1E8;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1E8;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1EC;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1EC;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1EC;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1F0;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1F0;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1F0;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1F4;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1F4;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1F4;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1F8;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1F8;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1F8;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1FC;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_1FC;
	outsnd_alias_list_name = &outWeaponDef->weaponField_1FC;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_200;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_200;
	outsnd_alias_list_name = &outWeaponDef->weaponField_200;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_204;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_204;
	outsnd_alias_list_name = &outWeaponDef->weaponField_204;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_208;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_208;
	outsnd_alias_list_name = &outWeaponDef->weaponField_208;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_20C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_20C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_20C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_210;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_210;
	outsnd_alias_list_name = &outWeaponDef->weaponField_210;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_214;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_214;
	outsnd_alias_list_name = &outWeaponDef->weaponField_214;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_218;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_218;
	outsnd_alias_list_name = &outWeaponDef->weaponField_218;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_21C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_21C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_21C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_220;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_220;
	outsnd_alias_list_name = &outWeaponDef->weaponField_220;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_224;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_224;
	outsnd_alias_list_name = &outWeaponDef->weaponField_224;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_228;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_228;
	outsnd_alias_list_name = &outWeaponDef->weaponField_228;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_22C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_22C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_22C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_230;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_230;
	outsnd_alias_list_name = &outWeaponDef->weaponField_230;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_234;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_234;
	outsnd_alias_list_name = &outWeaponDef->weaponField_234;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_238;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_238;
	outsnd_alias_list_name = &outWeaponDef->weaponField_238;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_23C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_23C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_23C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_240;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_240;
	outsnd_alias_list_name = &outWeaponDef->weaponField_240;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_244;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_244;
	outsnd_alias_list_name = &outWeaponDef->weaponField_244;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_248;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_248;
	outsnd_alias_list_name = &outWeaponDef->weaponField_248;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_24C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_24C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_24C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->raiseSound;
	streamsnd_alias_list_name = &streamWeaponDef->raiseSound;
	outsnd_alias_list_name = &outWeaponDef->raiseSound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_254;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_254;
	outsnd_alias_list_name = &outWeaponDef->weaponField_254;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_258;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_258;
	outsnd_alias_list_name = &outWeaponDef->weaponField_258;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_25C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_25C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_25C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->putawaySound;
	streamsnd_alias_list_name = &streamWeaponDef->putawaySound;
	outsnd_alias_list_name = &outWeaponDef->putawaySound;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_264;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_264;
	outsnd_alias_list_name = &outWeaponDef->weaponField_264;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_268;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_268;
	outsnd_alias_list_name = &outWeaponDef->weaponField_268;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_26C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_26C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_26C;
	Save_snd_alias_list_name( false );
	if ( varWeaponDef->bounceSound )
	{
		outWeaponDef->bounceSound = reinterpret_cast< snd_alias_list_t * * >( DB_FindStreamData( varWeaponDef->bounceSound ) );
		assert( outWeaponDef->bounceSound != reinterpret_cast< snd_alias_list_name * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->bounceSound )
		{
			outWeaponDef->bounceSound = AllocSave_snd_alias_list_name();
			varsnd_alias_list_name = varWeaponDef->bounceSound;
			streamsnd_alias_list_name = outWeaponDef->bounceSound;
			DB_AddStreamPointer( varWeaponDef->bounceSound, outWeaponDef->bounceSound );
			outWeaponDef->bounceSound = reinterpret_cast< snd_alias_list_t * * >( 0xFFFFFFFF );
			Save_snd_alias_list_nameArray( true, 31 );
		}
	}
	varXString = &varWeaponDef->weaponField_274;
	streamXString = &streamWeaponDef->weaponField_274;
	outXString = &outWeaponDef->weaponField_274;
	Save_XString( false );
	varXString = &varWeaponDef->weaponField_278;
	streamXString = &streamWeaponDef->weaponField_278;
	outXString = &outWeaponDef->weaponField_278;
	Save_XString( false );
	varXString = &varWeaponDef->weaponField_27C;
	streamXString = &streamWeaponDef->weaponField_27C;
	outXString = &outWeaponDef->weaponField_27C;
	Save_XString( false );
	varint = &varWeaponDef->weaponField_280;
	streamint = &streamWeaponDef->weaponField_280;
	outint = &outWeaponDef->weaponField_280;
	Save_int( false );
	varint = &varWeaponDef->weaponField_284;
	streamint = &streamWeaponDef->weaponField_284;
	outint = &outWeaponDef->weaponField_284;
	Save_int( false );
	varint = &varWeaponDef->weaponField_288;
	streamint = &streamWeaponDef->weaponField_288;
	outint = &outWeaponDef->weaponField_288;
	Save_int( false );
	varFxEffectDefHandle = &varWeaponDef->viewShellEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->viewShellEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->viewShellEjectEffect;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldShellEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->worldShellEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->worldShellEjectEffect;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->viewLastShotEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->viewLastShotEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->viewLastShotEjectEffect;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldLastShotEjectEffect;
	streamFxEffectDefHandle = &streamWeaponDef->worldLastShotEjectEffect;
	outFxEffectDefHandle = &outWeaponDef->worldLastShotEjectEffect;
	Save_FxEffectDefHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_29C;
	streamMaterialHandle = &streamWeaponDef->weaponField_29C;
	outMaterialHandle = &outWeaponDef->weaponField_29C;
	Save_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_2A0;
	streamMaterialHandle = &streamWeaponDef->weaponField_2A0;
	outMaterialHandle = &outWeaponDef->weaponField_2A0;
	Save_MaterialHandle( false );
	varint = &varWeaponDef->weaponField_2A4;
	streamint = &streamWeaponDef->weaponField_2A4;
	outint = &outWeaponDef->weaponField_2A4;
	Save_int( false );
	varint = &varWeaponDef->weaponField_2A8;
	streamint = &streamWeaponDef->weaponField_2A8;
	outint = &outWeaponDef->weaponField_2A8;
	Save_int( false );
	varint = &varWeaponDef->weaponField_2AC;
	streamint = &streamWeaponDef->weaponField_2AC;
	outint = &outWeaponDef->weaponField_2AC;
	Save_int( false );
	varactiveReticleType_t = &varWeaponDef->activeReticleType;
	streamactiveReticleType_t = &streamWeaponDef->activeReticleType;
	outactiveReticleType_t = &outWeaponDef->activeReticleType;
	Save_activeReticleType_t( false );
	varvec3_t = &varWeaponDef->weaponField_2B4;
	streamvec3_t = &streamWeaponDef->weaponField_2B4;
	outvec3_t = &outWeaponDef->weaponField_2B4;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_2C0;
	streamvec3_t = &streamWeaponDef->weaponField_2C0;
	outvec3_t = &outWeaponDef->weaponField_2C0;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_308;
	streamvec3_t = &streamWeaponDef->weaponField_308;
	outvec3_t = &outWeaponDef->weaponField_308;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_314;
	streamvec3_t = &streamWeaponDef->weaponField_314;
	outvec3_t = &outWeaponDef->weaponField_314;
	Save_vec3_t( false );
	varvec2_t = &varWeaponDef->weaponField_320;
	streamvec2_t = &streamWeaponDef->weaponField_320;
	outvec2_t = &outWeaponDef->weaponField_320;
	Save_vec2_t( false );
	varfloat = &varWeaponDef->weaponField_328;
	streamfloat = &streamWeaponDef->weaponField_328;
	outfloat = &outWeaponDef->weaponField_328;
	Save_float( false );
	varvec3_t = &varWeaponDef->weaponField_2E4;
	streamvec3_t = &streamWeaponDef->weaponField_2E4;
	outvec3_t = &outWeaponDef->weaponField_2E4;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_2F0;
	streamvec3_t = &streamWeaponDef->weaponField_2F0;
	outvec3_t = &outWeaponDef->weaponField_2F0;
	Save_vec3_t( false );
	varvec2_t = &varWeaponDef->weaponField_2FC;
	streamvec2_t = &streamWeaponDef->weaponField_2FC;
	outvec2_t = &outWeaponDef->weaponField_2FC;
	Save_vec2_t( false );
	varfloat = &varWeaponDef->weaponField_304;
	streamfloat = &streamWeaponDef->weaponField_304;
	outfloat = &outWeaponDef->weaponField_304;
	Save_float( false );
	varvec3_t = &varWeaponDef->weaponField_2CC;
	streamvec3_t = &streamWeaponDef->weaponField_2CC;
	outvec3_t = &outWeaponDef->weaponField_2CC;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_2D8;
	streamvec3_t = &streamWeaponDef->weaponField_2D8;
	outvec3_t = &outWeaponDef->weaponField_2D8;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_32C;
	streamvec3_t = &streamWeaponDef->weaponField_32C;
	outvec3_t = &outWeaponDef->weaponField_32C;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_338;
	streamvec3_t = &streamWeaponDef->weaponField_338;
	outvec3_t = &outWeaponDef->weaponField_338;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_344;
	streamvec3_t = &streamWeaponDef->weaponField_344;
	outvec3_t = &outWeaponDef->weaponField_344;
	Save_vec3_t( false );
	varvec3_t = &varWeaponDef->weaponField_350;
	streamvec3_t = &streamWeaponDef->weaponField_350;
	outvec3_t = &outWeaponDef->weaponField_350;
	Save_vec3_t( false );
	varfloat = &varWeaponDef->weaponField_35C;
	streamfloat = &streamWeaponDef->weaponField_35C;
	outfloat = &outWeaponDef->weaponField_35C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_360;
	streamfloat = &streamWeaponDef->weaponField_360;
	outfloat = &outWeaponDef->weaponField_360;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_364;
	streamfloat = &streamWeaponDef->weaponField_364;
	outfloat = &outWeaponDef->weaponField_364;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_368;
	streamfloat = &streamWeaponDef->weaponField_368;
	outfloat = &outWeaponDef->weaponField_368;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_36C;
	streamfloat = &streamWeaponDef->weaponField_36C;
	outfloat = &outWeaponDef->weaponField_36C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_370;
	streamfloat = &streamWeaponDef->weaponField_370;
	outfloat = &outWeaponDef->weaponField_370;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_374;
	streamfloat = &streamWeaponDef->weaponField_374;
	outfloat = &outWeaponDef->weaponField_374;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_378;
	streamfloat = &streamWeaponDef->weaponField_378;
	outfloat = &outWeaponDef->weaponField_378;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_37C;
	streamfloat = &streamWeaponDef->weaponField_37C;
	outfloat = &outWeaponDef->weaponField_37C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_380;
	streamfloat = &streamWeaponDef->weaponField_380;
	outfloat = &outWeaponDef->weaponField_380;
	Save_float( false );
	varXModelPtr = varWeaponDef->weaponField_384;
	streamXModelPtr = streamWeaponDef->weaponField_384;
	outXModelPtr = outWeaponDef->weaponField_384;
	Save_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->weaponField_3C4;
	streamXModelPtr = &streamWeaponDef->weaponField_3C4;
	outXModelPtr = &outWeaponDef->weaponField_3C4;
	Save_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3C8;
	streamXModelPtr = &streamWeaponDef->weaponField_3C8;
	outXModelPtr = &outWeaponDef->weaponField_3C8;
	Save_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3CC;
	streamXModelPtr = &streamWeaponDef->weaponField_3CC;
	outXModelPtr = &outWeaponDef->weaponField_3CC;
	Save_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3D0;
	streamXModelPtr = &streamWeaponDef->weaponField_3D0;
	outXModelPtr = &outWeaponDef->weaponField_3D0;
	Save_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3D4;
	streamXModelPtr = &streamWeaponDef->weaponField_3D4;
	outXModelPtr = &outWeaponDef->weaponField_3D4;
	Save_XModelPtr( false );
	varMaterialHandle = &varWeaponDef->weaponField_3D8;
	streamMaterialHandle = &streamWeaponDef->weaponField_3D8;
	outMaterialHandle = &outWeaponDef->weaponField_3D8;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->hudIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->hudIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->hudIconRatio;
	Save_weaponIconRatioType_t( false );
	varMaterialHandle = &varWeaponDef->weaponField_3E0;
	streamMaterialHandle = &streamWeaponDef->weaponField_3E0;
	outMaterialHandle = &outWeaponDef->weaponField_3E0;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->ammoCounterIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->ammoCounterIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->ammoCounterIconRatio;
	Save_weaponIconRatioType_t( false );
	varammoCounterClipType_t = &varWeaponDef->ammoCounterClip;
	streamammoCounterClipType_t = &streamWeaponDef->ammoCounterClip;
	outammoCounterClipType_t = &outWeaponDef->ammoCounterClip;
	Save_ammoCounterClipType_t( false );
	varint = &varWeaponDef->weaponField_3EC;
	streamint = &streamWeaponDef->weaponField_3EC;
	outint = &outWeaponDef->weaponField_3EC;
	Save_int( false );
	varXString = &varWeaponDef->szAmmoName;
	streamXString = &streamWeaponDef->szAmmoName;
	outXString = &outWeaponDef->szAmmoName;
	Save_XString( false );
	varint = &varWeaponDef->weaponField_3F4;
	streamint = &streamWeaponDef->weaponField_3F4;
	outint = &outWeaponDef->weaponField_3F4;
	Save_int( false );
	varXString = &varWeaponDef->szClipName;
	streamXString = &streamWeaponDef->szClipName;
	outXString = &outWeaponDef->szClipName;
	Save_XString( false );
	varint = &varWeaponDef->weaponField_3FC;
	streamint = &streamWeaponDef->weaponField_3FC;
	outint = &outWeaponDef->weaponField_3FC;
	Save_int( false );
	varint = &varWeaponDef->weaponField_404;
	streamint = &streamWeaponDef->weaponField_404;
	outint = &outWeaponDef->weaponField_404;
	Save_int( false );
	varint = &varWeaponDef->weaponField_408;
	streamint = &streamWeaponDef->weaponField_408;
	outint = &outWeaponDef->weaponField_408;
	Save_int( false );
	varint = &varWeaponDef->weaponField_40C;
	streamint = &streamWeaponDef->weaponField_40C;
	outint = &outWeaponDef->weaponField_40C;
	Save_int( false );
	varXString = &varWeaponDef->weaponField_410;
	streamXString = &streamWeaponDef->weaponField_410;
	outXString = &outWeaponDef->weaponField_410;
	Save_XString( false );
	varint = &varWeaponDef->weaponField_414;
	streamint = &streamWeaponDef->weaponField_414;
	outint = &outWeaponDef->weaponField_414;
	Save_int( false );
	varint = &varWeaponDef->weaponField_418;
	streamint = &streamWeaponDef->weaponField_418;
	outint = &outWeaponDef->weaponField_418;
	Save_int( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_41C );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_41C );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_41C );
	Save_qboolean( false );
	varint = &varWeaponDef->weaponField_420;
	streamint = &streamWeaponDef->weaponField_420;
	outint = &outWeaponDef->weaponField_420;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_424;
	streamfloat = &streamWeaponDef->weaponField_424;
	outfloat = &outWeaponDef->weaponField_424;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_428;
	streamfloat = &streamWeaponDef->weaponField_428;
	outfloat = &outWeaponDef->weaponField_428;
	Save_float( false );
	varint = &varWeaponDef->weaponField_42C;
	streamint = &streamWeaponDef->weaponField_42C;
	outint = &outWeaponDef->weaponField_42C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_430;
	streamint = &streamWeaponDef->weaponField_430;
	outint = &outWeaponDef->weaponField_430;
	Save_int( false );
	varint = &varWeaponDef->weaponField_434;
	streamint = &streamWeaponDef->weaponField_434;
	outint = &outWeaponDef->weaponField_434;
	Save_int( false );
	varint = &varWeaponDef->weaponField_438;
	streamint = &streamWeaponDef->weaponField_438;
	outint = &outWeaponDef->weaponField_438;
	Save_int( false );
	varint = &varWeaponDef->weaponField_43C;
	streamint = &streamWeaponDef->weaponField_43C;
	outint = &outWeaponDef->weaponField_43C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_440;
	streamint = &streamWeaponDef->weaponField_440;
	outint = &outWeaponDef->weaponField_440;
	Save_int( false );
	varint = &varWeaponDef->weaponField_444;
	streamint = &streamWeaponDef->weaponField_444;
	outint = &outWeaponDef->weaponField_444;
	Save_int( false );
	varint = &varWeaponDef->weaponField_448;
	streamint = &streamWeaponDef->weaponField_448;
	outint = &outWeaponDef->weaponField_448;
	Save_int( false );
	varint = &varWeaponDef->weaponField_44C;
	streamint = &streamWeaponDef->weaponField_44C;
	outint = &outWeaponDef->weaponField_44C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_450;
	streamint = &streamWeaponDef->weaponField_450;
	outint = &outWeaponDef->weaponField_450;
	Save_int( false );
	varint = &varWeaponDef->weaponField_454;
	streamint = &streamWeaponDef->weaponField_454;
	outint = &outWeaponDef->weaponField_454;
	Save_int( false );
	varint = &varWeaponDef->weaponField_458;
	streamint = &streamWeaponDef->weaponField_458;
	outint = &outWeaponDef->weaponField_458;
	Save_int( false );
	varint = &varWeaponDef->weaponField_45C;
	streamint = &streamWeaponDef->weaponField_45C;
	outint = &outWeaponDef->weaponField_45C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_460;
	streamint = &streamWeaponDef->weaponField_460;
	outint = &outWeaponDef->weaponField_460;
	Save_int( false );
	varint = &varWeaponDef->weaponField_464;
	streamint = &streamWeaponDef->weaponField_464;
	outint = &outWeaponDef->weaponField_464;
	Save_int( false );
	varint = &varWeaponDef->weaponField_468;
	streamint = &streamWeaponDef->weaponField_468;
	outint = &outWeaponDef->weaponField_468;
	Save_int( false );
	varint = &varWeaponDef->weaponField_46C;
	streamint = &streamWeaponDef->weaponField_46C;
	outint = &outWeaponDef->weaponField_46C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_470;
	streamint = &streamWeaponDef->weaponField_470;
	outint = &outWeaponDef->weaponField_470;
	Save_int( false );
	varint = &varWeaponDef->weaponField_474;
	streamint = &streamWeaponDef->weaponField_474;
	outint = &outWeaponDef->weaponField_474;
	Save_int( false );
	varint = &varWeaponDef->weaponField_478;
	streamint = &streamWeaponDef->weaponField_478;
	outint = &outWeaponDef->weaponField_478;
	Save_int( false );
	varint = &varWeaponDef->weaponField_47C;
	streamint = &streamWeaponDef->weaponField_47C;
	outint = &outWeaponDef->weaponField_47C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_480;
	streamint = &streamWeaponDef->weaponField_480;
	outint = &outWeaponDef->weaponField_480;
	Save_int( false );
	varint = &varWeaponDef->weaponField_484;
	streamint = &streamWeaponDef->weaponField_484;
	outint = &outWeaponDef->weaponField_484;
	Save_int( false );
	varint = &varWeaponDef->weaponField_488;
	streamint = &streamWeaponDef->weaponField_488;
	outint = &outWeaponDef->weaponField_488;
	Save_int( false );
	varint = &varWeaponDef->weaponField_48C;
	streamint = &streamWeaponDef->weaponField_48C;
	outint = &outWeaponDef->weaponField_48C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_490;
	streamint = &streamWeaponDef->weaponField_490;
	outint = &outWeaponDef->weaponField_490;
	Save_int( false );
	varint = &varWeaponDef->weaponField_494;
	streamint = &streamWeaponDef->weaponField_494;
	outint = &outWeaponDef->weaponField_494;
	Save_int( false );
	varint = &varWeaponDef->weaponField_498;
	streamint = &streamWeaponDef->weaponField_498;
	outint = &outWeaponDef->weaponField_498;
	Save_int( false );
	varint = &varWeaponDef->weaponField_49C;
	streamint = &streamWeaponDef->weaponField_49C;
	outint = &outWeaponDef->weaponField_49C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4A0;
	streamint = &streamWeaponDef->weaponField_4A0;
	outint = &outWeaponDef->weaponField_4A0;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4A4;
	streamint = &streamWeaponDef->weaponField_4A4;
	outint = &outWeaponDef->weaponField_4A4;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4A8;
	streamint = &streamWeaponDef->weaponField_4A8;
	outint = &outWeaponDef->weaponField_4A8;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4AC;
	streamint = &streamWeaponDef->weaponField_4AC;
	outint = &outWeaponDef->weaponField_4AC;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4B0;
	streamint = &streamWeaponDef->weaponField_4B0;
	outint = &outWeaponDef->weaponField_4B0;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4B4;
	streamint = &streamWeaponDef->weaponField_4B4;
	outint = &outWeaponDef->weaponField_4B4;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4B8;
	streamint = &streamWeaponDef->weaponField_4B8;
	outint = &outWeaponDef->weaponField_4B8;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4BC;
	streamint = &streamWeaponDef->weaponField_4BC;
	outint = &outWeaponDef->weaponField_4BC;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4C0;
	streamint = &streamWeaponDef->weaponField_4C0;
	outint = &outWeaponDef->weaponField_4C0;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4C4;
	streamint = &streamWeaponDef->weaponField_4C4;
	outint = &outWeaponDef->weaponField_4C4;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4C8;
	streamint = &streamWeaponDef->weaponField_4C8;
	outint = &outWeaponDef->weaponField_4C8;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4CC;
	streamint = &streamWeaponDef->weaponField_4CC;
	outint = &outWeaponDef->weaponField_4CC;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4D0;
	streamint = &streamWeaponDef->weaponField_4D0;
	outint = &outWeaponDef->weaponField_4D0;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4D4;
	streamint = &streamWeaponDef->weaponField_4D4;
	outint = &outWeaponDef->weaponField_4D4;
	Save_int( false );
	varint = &varWeaponDef->weaponField_4D8;
	streamint = &streamWeaponDef->weaponField_4D8;
	outint = &outWeaponDef->weaponField_4D8;
	Save_int( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_4DC );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_4DC );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_4DC );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_4E0 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_4E0 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_4E0 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_4E4 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_4E4 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_4E4 );
	Save_qboolean( false );
	varfloat = &varWeaponDef->weaponField_4E8;
	streamfloat = &streamWeaponDef->weaponField_4E8;
	outfloat = &outWeaponDef->weaponField_4E8;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_4EC;
	streamfloat = &streamWeaponDef->weaponField_4EC;
	outfloat = &outWeaponDef->weaponField_4EC;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_4F0;
	streamfloat = &streamWeaponDef->weaponField_4F0;
	outfloat = &outWeaponDef->weaponField_4F0;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_4F4 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_4F4 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_4F4 );
	Save_qboolean( false );
	varfloat = &varWeaponDef->weaponField_4F8;
	streamfloat = &streamWeaponDef->weaponField_4F8;
	outfloat = &outWeaponDef->weaponField_4F8;
	Save_float( false );
	varfloat = &varWeaponDef->enemyCrosshairRange;
	streamfloat = &streamWeaponDef->enemyCrosshairRange;
	outfloat = &outWeaponDef->enemyCrosshairRange;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_500 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_500 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_500 );
	Save_qboolean( false );
	varfloat = &varWeaponDef->weaponField_504;
	streamfloat = &streamWeaponDef->weaponField_504;
	outfloat = &outWeaponDef->weaponField_504;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_508;
	streamfloat = &streamWeaponDef->weaponField_508;
	outfloat = &outWeaponDef->weaponField_508;
	Save_float( false );
	varfloat = &varWeaponDef->sprintDurationScale;
	streamfloat = &streamWeaponDef->sprintDurationScale;
	outfloat = &outWeaponDef->sprintDurationScale;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_510;
	streamfloat = &streamWeaponDef->weaponField_510;
	outfloat = &outWeaponDef->weaponField_510;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_514;
	streamfloat = &streamWeaponDef->weaponField_514;
	outfloat = &outWeaponDef->weaponField_514;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_518;
	streamfloat = &streamWeaponDef->weaponField_518;
	outfloat = &outWeaponDef->weaponField_518;
	Save_float( false );
	varMaterialHandle = &varWeaponDef->weaponField_51C;
	streamMaterialHandle = &streamWeaponDef->weaponField_51C;
	outMaterialHandle = &outWeaponDef->weaponField_51C;
	Save_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_520;
	streamMaterialHandle = &streamWeaponDef->weaponField_520;
	outMaterialHandle = &outWeaponDef->weaponField_520;
	Save_MaterialHandle( false );
	varweapOverlayReticle_t = &varWeaponDef->overlayReticle;
	streamweapOverlayReticle_t = &streamWeaponDef->overlayReticle;
	outweapOverlayReticle_t = &outWeaponDef->overlayReticle;
	Save_weapOverlayReticle_t( false );
	varWeapOverlayInteface_t = &varWeaponDef->overlayInterface;
	streamWeapOverlayInteface_t = &streamWeaponDef->overlayInterface;
	outWeapOverlayInteface_t = &outWeaponDef->overlayInterface;
	Save_WeapOverlayInteface_t( false );
	varfloat = &varWeaponDef->weaponField_52C;
	streamfloat = &streamWeaponDef->weaponField_52C;
	outfloat = &outWeaponDef->weaponField_52C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_530;
	streamfloat = &streamWeaponDef->weaponField_530;
	outfloat = &outWeaponDef->weaponField_530;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_534;
	streamfloat = &streamWeaponDef->weaponField_534;
	outfloat = &outWeaponDef->weaponField_534;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_538;
	streamfloat = &streamWeaponDef->weaponField_538;
	outfloat = &outWeaponDef->weaponField_538;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_53C;
	streamfloat = &streamWeaponDef->weaponField_53C;
	outfloat = &outWeaponDef->weaponField_53C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_540;
	streamfloat = &streamWeaponDef->weaponField_540;
	outfloat = &outWeaponDef->weaponField_540;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_544;
	streamfloat = &streamWeaponDef->weaponField_544;
	outfloat = &outWeaponDef->weaponField_544;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_548;
	streamfloat = &streamWeaponDef->weaponField_548;
	outfloat = &outWeaponDef->weaponField_548;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_54C;
	streamfloat = &streamWeaponDef->weaponField_54C;
	outfloat = &outWeaponDef->weaponField_54C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_550;
	streamfloat = &streamWeaponDef->weaponField_550;
	outfloat = &outWeaponDef->weaponField_550;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_554;
	streamfloat = &streamWeaponDef->weaponField_554;
	outfloat = &outWeaponDef->weaponField_554;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_558;
	streamfloat = &streamWeaponDef->weaponField_558;
	outfloat = &outWeaponDef->weaponField_558;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_55C;
	streamfloat = &streamWeaponDef->weaponField_55C;
	outfloat = &outWeaponDef->weaponField_55C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_560;
	streamfloat = &streamWeaponDef->weaponField_560;
	outfloat = &outWeaponDef->weaponField_560;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_564;
	streamfloat = &streamWeaponDef->weaponField_564;
	outfloat = &outWeaponDef->weaponField_564;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_568;
	streamfloat = &streamWeaponDef->weaponField_568;
	outfloat = &outWeaponDef->weaponField_568;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_56C;
	streamfloat = &streamWeaponDef->weaponField_56C;
	outfloat = &outWeaponDef->weaponField_56C;
	Save_float( false );
	varint = &varWeaponDef->iAdsTransInTime;
	streamint = &streamWeaponDef->iAdsTransInTime;
	outint = &outWeaponDef->iAdsTransInTime;
	Save_int( false );
	varint = &varWeaponDef->iAdsTransOutTime;
	streamint = &streamWeaponDef->iAdsTransOutTime;
	outint = &outWeaponDef->iAdsTransOutTime;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_578;
	streamfloat = &streamWeaponDef->weaponField_578;
	outfloat = &outWeaponDef->weaponField_578;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_57C;
	streamfloat = &streamWeaponDef->weaponField_57C;
	outfloat = &outWeaponDef->weaponField_57C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_580;
	streamfloat = &streamWeaponDef->weaponField_580;
	outfloat = &outWeaponDef->weaponField_580;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_584;
	streamfloat = &streamWeaponDef->weaponField_584;
	outfloat = &outWeaponDef->weaponField_584;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_588;
	streamfloat = &streamWeaponDef->weaponField_588;
	outfloat = &outWeaponDef->weaponField_588;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_58C;
	streamfloat = &streamWeaponDef->weaponField_58C;
	outfloat = &outWeaponDef->weaponField_58C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_590;
	streamfloat = &streamWeaponDef->weaponField_590;
	outfloat = &outWeaponDef->weaponField_590;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_594;
	streamfloat = &streamWeaponDef->weaponField_594;
	outfloat = &outWeaponDef->weaponField_594;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_598;
	streamfloat = &streamWeaponDef->weaponField_598;
	outfloat = &outWeaponDef->weaponField_598;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_59C;
	streamfloat = &streamWeaponDef->weaponField_59C;
	outfloat = &outWeaponDef->weaponField_59C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5A0;
	streamfloat = &streamWeaponDef->weaponField_5A0;
	outfloat = &outWeaponDef->weaponField_5A0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5A4;
	streamfloat = &streamWeaponDef->weaponField_5A4;
	outfloat = &outWeaponDef->weaponField_5A4;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5A8;
	streamfloat = &streamWeaponDef->weaponField_5A8;
	outfloat = &outWeaponDef->weaponField_5A8;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5AC;
	streamfloat = &streamWeaponDef->weaponField_5AC;
	outfloat = &outWeaponDef->weaponField_5AC;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5B0;
	streamfloat = &streamWeaponDef->weaponField_5B0;
	outfloat = &outWeaponDef->weaponField_5B0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5B4;
	streamfloat = &streamWeaponDef->weaponField_5B4;
	outfloat = &outWeaponDef->weaponField_5B4;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5B8;
	streamfloat = &streamWeaponDef->weaponField_5B8;
	outfloat = &outWeaponDef->weaponField_5B8;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5BC;
	streamfloat = &streamWeaponDef->weaponField_5BC;
	outfloat = &outWeaponDef->weaponField_5BC;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5C0;
	streamfloat = &streamWeaponDef->weaponField_5C0;
	outfloat = &outWeaponDef->weaponField_5C0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5C4;
	streamfloat = &streamWeaponDef->weaponField_5C4;
	outfloat = &outWeaponDef->weaponField_5C4;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5C8;
	streamfloat = &streamWeaponDef->weaponField_5C8;
	outfloat = &outWeaponDef->weaponField_5C8;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5CC );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5CC );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5CC );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5D0 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5D0 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5D0 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5D4 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5D4 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5D4 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5D8 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5D8 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5D8 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5DC );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5DC );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5DC );
	Save_qboolean( false );
	varfloat = &varWeaponDef->weaponField_5E0;
	streamfloat = &streamWeaponDef->weaponField_5E0;
	outfloat = &outWeaponDef->weaponField_5E0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_5E4;
	streamfloat = &streamWeaponDef->weaponField_5E4;
	outfloat = &outWeaponDef->weaponField_5E4;
	Save_float( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5E8 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5E8 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5E8 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5EC );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5EC );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5EC );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5F8 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5F8 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5F8 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_5FC );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_5FC );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_5FC );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_600 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_600 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_600 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_604 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_604 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_604 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_608 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_608 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_608 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_60C );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_60C );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_60C );
	Save_qboolean( false );
	varMaterialHandle = &varWeaponDef->weaponField_610;
	streamMaterialHandle = &streamWeaponDef->weaponField_610;
	outMaterialHandle = &outWeaponDef->weaponField_610;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->killIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->killIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->killIconRatio;
	Save_weaponIconRatioType_t( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_618 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_618 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_618 );
	Save_qboolean( false );
	varMaterialHandle = &varWeaponDef->weaponField_61C;
	streamMaterialHandle = &streamWeaponDef->weaponField_61C;
	outMaterialHandle = &outWeaponDef->weaponField_61C;
	Save_MaterialHandle( false );
	varweaponIconRatioType_t = &varWeaponDef->dpadIconRatio;
	streamweaponIconRatioType_t = &streamWeaponDef->dpadIconRatio;
	outweaponIconRatioType_t = &outWeaponDef->dpadIconRatio;
	Save_weaponIconRatioType_t( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_624 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_624 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_624 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_628 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_628 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_628 );
	Save_qboolean( false );
	varint = &varWeaponDef->weaponField_630;
	streamint = &streamWeaponDef->weaponField_630;
	outint = &outWeaponDef->weaponField_630;
	Save_int( false );
	varint = &varWeaponDef->weaponField_634;
	streamint = &streamWeaponDef->weaponField_634;
	outint = &outWeaponDef->weaponField_634;
	Save_int( false );
	varXString = &varWeaponDef->weaponField_638;
	streamXString = &streamWeaponDef->weaponField_638;
	outXString = &outWeaponDef->weaponField_638;
	Save_XString( false );
	varuint = &varWeaponDef->weaponField_63C;
	streamuint = &streamWeaponDef->weaponField_63C;
	outuint = &outWeaponDef->weaponField_63C;
	Save_uint( false );
	varint = &varWeaponDef->weaponField_640;
	streamint = &streamWeaponDef->weaponField_640;
	outint = &outWeaponDef->weaponField_640;
	Save_int( false );
	varint = &varWeaponDef->weaponField_644;
	streamint = &streamWeaponDef->weaponField_644;
	outint = &outWeaponDef->weaponField_644;
	Save_int( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_648 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_648 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_648 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_64C );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_64C );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_64C );
	Save_qboolean( false );
	varint = &varWeaponDef->weaponField_650;
	streamint = &streamWeaponDef->weaponField_650;
	outint = &outWeaponDef->weaponField_650;
	Save_int( false );
	varint = &varWeaponDef->weaponField_654;
	streamint = &streamWeaponDef->weaponField_654;
	outint = &outWeaponDef->weaponField_654;
	Save_int( false );
	varint = &varWeaponDef->weaponField_658;
	streamint = &streamWeaponDef->weaponField_658;
	outint = &outWeaponDef->weaponField_658;
	Save_int( false );
	varint = &varWeaponDef->weaponField_65C;
	streamint = &streamWeaponDef->weaponField_65C;
	outint = &outWeaponDef->weaponField_65C;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_660;
	streamfloat = &streamWeaponDef->weaponField_660;
	outfloat = &outWeaponDef->weaponField_660;
	Save_float( false );
	varint = &varWeaponDef->iProjectileSpeed;
	streamint = &streamWeaponDef->iProjectileSpeed;
	outint = &outWeaponDef->iProjectileSpeed;
	Save_int( false );
	varint = &varWeaponDef->weaponField_668;
	streamint = &streamWeaponDef->weaponField_668;
	outint = &outWeaponDef->weaponField_668;
	Save_int( false );
	varint = &varWeaponDef->weaponField_66C;
	streamint = &streamWeaponDef->weaponField_66C;
	outint = &outWeaponDef->weaponField_66C;
	Save_int( false );
	varint = &varWeaponDef->weaponField_670;
	streamint = &streamWeaponDef->weaponField_670;
	outint = &outWeaponDef->weaponField_670;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_674;
	streamfloat = &streamWeaponDef->weaponField_674;
	outfloat = &outWeaponDef->weaponField_674;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_678;
	streamfloat = &streamWeaponDef->weaponField_678;
	outfloat = &outWeaponDef->weaponField_678;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_67C;
	streamfloat = &streamWeaponDef->weaponField_67C;
	outfloat = &outWeaponDef->weaponField_67C;
	Save_float( false );
	varXModelPtr = &varWeaponDef->weaponField_680;
	streamXModelPtr = &streamWeaponDef->weaponField_680;
	outXModelPtr = &outWeaponDef->weaponField_680;
	Save_XModelPtr( false );
	varweapProjExposion_t = &varWeaponDef->projExplosion;
	streamweapProjExposion_t = &streamWeaponDef->projExplosion;
	outweapProjExposion_t = &outWeaponDef->projExplosion;
	Save_weapProjExposion_t( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_688;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_688;
	outFxEffectDefHandle = &outWeaponDef->weaponField_688;
	Save_FxEffectDefHandle( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_68C );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_68C );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_68C );
	Save_qboolean( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_690;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_690;
	outFxEffectDefHandle = &outWeaponDef->weaponField_690;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_694;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_694;
	outsnd_alias_list_name = &outWeaponDef->weaponField_694;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_698;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_698;
	outsnd_alias_list_name = &outWeaponDef->weaponField_698;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_69C;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_69C;
	outsnd_alias_list_name = &outWeaponDef->weaponField_69C;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_6A0;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_6A0;
	outsnd_alias_list_name = &outWeaponDef->weaponField_6A0;
	Save_snd_alias_list_name( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_6A4 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_6A4 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_6A4 );
	Save_qboolean( false );
	varWeapStickinessType = &varWeaponDef->stickiness;
	streamWeapStickinessType = &streamWeaponDef->stickiness;
	outWeapStickinessType = &outWeaponDef->stickiness;
	Save_WeapStickinessType( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_6AC );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_6AC );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_6AC );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_6B0 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_6B0 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_6B0 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_6B4 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_6B4 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_6B4 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_6B8 );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_6B8 );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_6B8 );
	Save_qboolean( false );
	varqboolean = reinterpret_cast< qboolean * >( &varWeaponDef->weaponField_6BC );
	streamqboolean = reinterpret_cast< qboolean * >( &streamWeaponDef->weaponField_6BC );
	outqboolean = reinterpret_cast< qboolean * >( &outWeaponDef->weaponField_6BC );
	Save_qboolean( false );
	varfloat = &varWeaponDef->weaponField_6C0;
	streamfloat = &streamWeaponDef->weaponField_6C0;
	outfloat = &outWeaponDef->weaponField_6C0;
	Save_float( false );
	varfloat = varWeaponDef->weaponField_6C4;
	streamfloat = streamWeaponDef->weaponField_6C4;
	outfloat = outWeaponDef->weaponField_6C4;
	Save_floatArray( false, 31 );
	varfloat = varWeaponDef->weaponField_740;
	streamfloat = streamWeaponDef->weaponField_740;
	outfloat = outWeaponDef->weaponField_740;
	Save_floatArray( false, 31 );
	varFxEffectDefHandle = &varWeaponDef->weaponField_7BC;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_7BC;
	outFxEffectDefHandle = &outWeaponDef->weaponField_7BC;
	Save_FxEffectDefHandle( false );
	varvec3_t = &varWeaponDef->weaponField_7C0;
	streamvec3_t = &streamWeaponDef->weaponField_7C0;
	outvec3_t = &outWeaponDef->weaponField_7C0;
	Save_vec3_t( false );
	varguidedMissileType_t = &varWeaponDef->guidedMissileType;
	streamguidedMissileType_t = &streamWeaponDef->guidedMissileType;
	outguidedMissileType_t = &outWeaponDef->guidedMissileType;
	Save_guidedMissileType_t( false );
	varfloat = &varWeaponDef->weaponField_7D0;
	streamfloat = &streamWeaponDef->weaponField_7D0;
	outfloat = &outWeaponDef->weaponField_7D0;
	Save_float( false );
	varint = &varWeaponDef->weaponField_7D4;
	streamint = &streamWeaponDef->weaponField_7D4;
	outint = &outWeaponDef->weaponField_7D4;
	Save_int( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_7D8;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_7D8;
	outFxEffectDefHandle = &outWeaponDef->weaponField_7D8;
	Save_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_7DC;
	streamsnd_alias_list_name = &streamWeaponDef->weaponField_7DC;
	outsnd_alias_list_name = &outWeaponDef->weaponField_7DC;
	Save_snd_alias_list_name( false );
	varfloat = &varWeaponDef->weaponField_7E0;
	streamfloat = &streamWeaponDef->weaponField_7E0;
	outfloat = &outWeaponDef->weaponField_7E0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_7E4;
	streamfloat = &streamWeaponDef->weaponField_7E4;
	outfloat = &outWeaponDef->weaponField_7E4;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_7E8;
	streamfloat = &streamWeaponDef->weaponField_7E8;
	outfloat = &outWeaponDef->weaponField_7E8;
	Save_float( false );
	varint = &varWeaponDef->weaponField_7EC;
	streamint = &streamWeaponDef->weaponField_7EC;
	outint = &outWeaponDef->weaponField_7EC;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_7F0;
	streamfloat = &streamWeaponDef->weaponField_7F0;
	outfloat = &outWeaponDef->weaponField_7F0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_7F4;
	streamfloat = &streamWeaponDef->weaponField_7F4;
	outfloat = &outWeaponDef->weaponField_7F4;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_7F8;
	streamfloat = &streamWeaponDef->weaponField_7F8;
	outfloat = &outWeaponDef->weaponField_7F8;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_7FC;
	streamfloat = &streamWeaponDef->weaponField_7FC;
	outfloat = &outWeaponDef->weaponField_7FC;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_800;
	streamfloat = &streamWeaponDef->weaponField_800;
	outfloat = &outWeaponDef->weaponField_800;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_804;
	streamfloat = &streamWeaponDef->weaponField_804;
	outfloat = &outWeaponDef->weaponField_804;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_808;
	streamfloat = &streamWeaponDef->weaponField_808;
	outfloat = &outWeaponDef->weaponField_808;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_80C;
	streamfloat = &streamWeaponDef->weaponField_80C;
	outfloat = &outWeaponDef->weaponField_80C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_810;
	streamfloat = &streamWeaponDef->weaponField_810;
	outfloat = &outWeaponDef->weaponField_810;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_814;
	streamfloat = &streamWeaponDef->weaponField_814;
	outfloat = &outWeaponDef->weaponField_814;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_818;
	streamfloat = &streamWeaponDef->weaponField_818;
	outfloat = &outWeaponDef->weaponField_818;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_81C;
	streamfloat = &streamWeaponDef->weaponField_81C;
	outfloat = &outWeaponDef->weaponField_81C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_820;
	streamfloat = &streamWeaponDef->weaponField_820;
	outfloat = &outWeaponDef->weaponField_820;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_824;
	streamfloat = &streamWeaponDef->weaponField_824;
	outfloat = &outWeaponDef->weaponField_824;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_828;
	streamfloat = &streamWeaponDef->weaponField_828;
	outfloat = &outWeaponDef->weaponField_828;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_82C;
	streamfloat = &streamWeaponDef->weaponField_82C;
	outfloat = &outWeaponDef->weaponField_82C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_830;
	streamfloat = &streamWeaponDef->weaponField_830;
	outfloat = &outWeaponDef->weaponField_830;
	Save_float( false );
	varint = &varWeaponDef->weaponField_834;
	streamint = &streamWeaponDef->weaponField_834;
	outint = &outWeaponDef->weaponField_834;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_838;
	streamfloat = &streamWeaponDef->weaponField_838;
	outfloat = &outWeaponDef->weaponField_838;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_83C;
	streamfloat = &streamWeaponDef->weaponField_83C;
	outfloat = &outWeaponDef->weaponField_83C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_840;
	streamfloat = &streamWeaponDef->weaponField_840;
	outfloat = &outWeaponDef->weaponField_840;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_844;
	streamfloat = &streamWeaponDef->weaponField_844;
	outfloat = &outWeaponDef->weaponField_844;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_848;
	streamfloat = &streamWeaponDef->weaponField_848;
	outfloat = &outWeaponDef->weaponField_848;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_84C;
	streamfloat = &streamWeaponDef->weaponField_84C;
	outfloat = &outWeaponDef->weaponField_84C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_850;
	streamfloat = &streamWeaponDef->weaponField_850;
	outfloat = &outWeaponDef->weaponField_850;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_854;
	streamfloat = &streamWeaponDef->weaponField_854;
	outfloat = &outWeaponDef->weaponField_854;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_858;
	streamfloat = &streamWeaponDef->weaponField_858;
	outfloat = &outWeaponDef->weaponField_858;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_85C;
	streamfloat = &streamWeaponDef->weaponField_85C;
	outfloat = &outWeaponDef->weaponField_85C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_860;
	streamfloat = &streamWeaponDef->weaponField_860;
	outfloat = &outWeaponDef->weaponField_860;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_864;
	streamfloat = &streamWeaponDef->weaponField_864;
	outfloat = &outWeaponDef->weaponField_864;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_868;
	streamfloat = &streamWeaponDef->weaponField_868;
	outfloat = &outWeaponDef->weaponField_868;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_86C;
	streamfloat = &streamWeaponDef->weaponField_86C;
	outfloat = &outWeaponDef->weaponField_86C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_870;
	streamfloat = &streamWeaponDef->weaponField_870;
	outfloat = &outWeaponDef->weaponField_870;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_874;
	streamfloat = &streamWeaponDef->weaponField_874;
	outfloat = &outWeaponDef->weaponField_874;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_878;
	streamfloat = &streamWeaponDef->weaponField_878;
	outfloat = &outWeaponDef->weaponField_878;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_87C;
	streamfloat = &streamWeaponDef->weaponField_87C;
	outfloat = &outWeaponDef->weaponField_87C;
	Save_float( false );
	varXString = &varWeaponDef->accuracyGraphName[0];
	streamXString = &streamWeaponDef->accuracyGraphName[0];
	outXString = &outWeaponDef->accuracyGraphName[0];
	Save_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[0] )
	{
		outWeaponDef->accuracyGraphKnots[0] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->accuracyGraphKnots[0] ) );
		assert( outWeaponDef->accuracyGraphKnots[0] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->accuracyGraphKnots[0] )
		{
			outWeaponDef->accuracyGraphKnots[0] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->accuracyGraphKnots[0];
			streamvec2_t = outWeaponDef->accuracyGraphKnots[0];
			DB_AddStreamPointer( varWeaponDef->accuracyGraphKnots[0], outWeaponDef->accuracyGraphKnots[0] );
			outWeaponDef->accuracyGraphKnots[0] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[0] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[0] )
	{
		outWeaponDef->originalAccuracyGraphKnots[0] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[0] ) );
		assert( outWeaponDef->originalAccuracyGraphKnots[0] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->originalAccuracyGraphKnots[0] )
		{
			outWeaponDef->originalAccuracyGraphKnots[0] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[0];
			streamvec2_t = outWeaponDef->originalAccuracyGraphKnots[0];
			DB_AddStreamPointer( varWeaponDef->originalAccuracyGraphKnots[0], outWeaponDef->originalAccuracyGraphKnots[0] );
			outWeaponDef->originalAccuracyGraphKnots[0] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[0] );
		}
	}
	varint = &varWeaponDef->accuracyGraphKnotCount[0];
	streamint = &streamWeaponDef->accuracyGraphKnotCount[0];
	outint = &outWeaponDef->accuracyGraphKnotCount[0];
	Save_int( false );
	varint = &varWeaponDef->originalAccuracyGraphKnotCount[0];
	streamint = &streamWeaponDef->originalAccuracyGraphKnotCount[0];
	outint = &outWeaponDef->originalAccuracyGraphKnotCount[0];
	Save_int( false );
	varXString = &varWeaponDef->accuracyGraphName[1];
	streamXString = &streamWeaponDef->accuracyGraphName[1];
	outXString = &outWeaponDef->accuracyGraphName[1];
	Save_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[1] )
	{
		outWeaponDef->accuracyGraphKnots[1] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->accuracyGraphKnots[1] ) );
		assert( outWeaponDef->accuracyGraphKnots[1] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->accuracyGraphKnots[1] )
		{
			outWeaponDef->accuracyGraphKnots[1] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->accuracyGraphKnots[1];
			streamvec2_t = outWeaponDef->accuracyGraphKnots[1];
			DB_AddStreamPointer( varWeaponDef->accuracyGraphKnots[1], outWeaponDef->accuracyGraphKnots[1] );
			outWeaponDef->accuracyGraphKnots[1] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[1] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[1] )
	{
		outWeaponDef->originalAccuracyGraphKnots[1] = reinterpret_cast< vec2_t * >( DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[1] ) );
		assert( outWeaponDef->originalAccuracyGraphKnots[1] != reinterpret_cast< vec2_t * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->originalAccuracyGraphKnots[1] )
		{
			outWeaponDef->originalAccuracyGraphKnots[1] = AllocSave_vec2_t();
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[1];
			streamvec2_t = outWeaponDef->originalAccuracyGraphKnots[1];
			DB_AddStreamPointer( varWeaponDef->originalAccuracyGraphKnots[1], outWeaponDef->originalAccuracyGraphKnots[1] );
			outWeaponDef->originalAccuracyGraphKnots[1] = reinterpret_cast< vec2_t * >( 0xFFFFFFFF );
			Save_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[1] );
		}
	}
	varint = &varWeaponDef->accuracyGraphKnotCount[1];
	streamint = &streamWeaponDef->accuracyGraphKnotCount[1];
	outint = &outWeaponDef->accuracyGraphKnotCount[1];
	Save_int( false );
	varint = &varWeaponDef->originalAccuracyGraphKnotCount[1];
	streamint = &streamWeaponDef->originalAccuracyGraphKnotCount[1];
	outint = &outWeaponDef->originalAccuracyGraphKnotCount[1];
	Save_int( false );
	varint = &varWeaponDef->weaponField_8A8;
	streamint = &streamWeaponDef->weaponField_8A8;
	outint = &outWeaponDef->weaponField_8A8;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_8AC;
	streamfloat = &streamWeaponDef->weaponField_8AC;
	outfloat = &outWeaponDef->weaponField_8AC;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8B0;
	streamfloat = &streamWeaponDef->weaponField_8B0;
	outfloat = &outWeaponDef->weaponField_8B0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8B4;
	streamfloat = &streamWeaponDef->weaponField_8B4;
	outfloat = &outWeaponDef->weaponField_8B4;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8B8;
	streamfloat = &streamWeaponDef->weaponField_8B8;
	outfloat = &outWeaponDef->weaponField_8B8;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8BC;
	streamfloat = &streamWeaponDef->weaponField_8BC;
	outfloat = &outWeaponDef->weaponField_8BC;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8C0;
	streamfloat = &streamWeaponDef->weaponField_8C0;
	outfloat = &outWeaponDef->weaponField_8C0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8C4;
	streamfloat = &streamWeaponDef->weaponField_8C4;
	outfloat = &outWeaponDef->weaponField_8C4;
	Save_float( false );
	varfloat = varWeaponDef->weaponField_8C8;
	streamfloat = streamWeaponDef->weaponField_8C8;
	outfloat = outWeaponDef->weaponField_8C8;
	Save_floatArray( false, 2 );
	varfloat = varWeaponDef->weaponField_8D0;
	streamfloat = streamWeaponDef->weaponField_8D0;
	outfloat = outWeaponDef->weaponField_8D0;
	Save_floatArray( false, 2 );
	varfloat = &varWeaponDef->weaponField_8D8;
	streamfloat = &streamWeaponDef->weaponField_8D8;
	outfloat = &outWeaponDef->weaponField_8D8;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8DC;
	streamfloat = &streamWeaponDef->weaponField_8DC;
	outfloat = &outWeaponDef->weaponField_8DC;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8E0;
	streamfloat = &streamWeaponDef->weaponField_8E0;
	outfloat = &outWeaponDef->weaponField_8E0;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8E4;
	streamfloat = &streamWeaponDef->weaponField_8E4;
	outfloat = &outWeaponDef->weaponField_8E4;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8E8;
	streamfloat = &streamWeaponDef->weaponField_8E8;
	outfloat = &outWeaponDef->weaponField_8E8;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_8EC;
	streamfloat = &streamWeaponDef->weaponField_8EC;
	outfloat = &outWeaponDef->weaponField_8EC;
	Save_float( false );
	varXString = &varWeaponDef->weaponField_8F0;
	streamXString = &streamWeaponDef->weaponField_8F0;
	outXString = &outWeaponDef->weaponField_8F0;
	Save_XString( false );
	varXString = &varWeaponDef->weaponField_8F4;
	streamXString = &streamWeaponDef->weaponField_8F4;
	outXString = &outWeaponDef->weaponField_8F4;
	Save_XString( false );
	varint = &varWeaponDef->weaponField_8F8;
	streamint = &streamWeaponDef->weaponField_8F8;
	outint = &outWeaponDef->weaponField_8F8;
	Save_int( false );
	varfloat = &varWeaponDef->weaponField_900;
	streamfloat = &streamWeaponDef->weaponField_900;
	outfloat = &outWeaponDef->weaponField_900;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_904;
	streamfloat = &streamWeaponDef->weaponField_904;
	outfloat = &outWeaponDef->weaponField_904;
	Save_float( false );
	varXString = &varWeaponDef->weaponField_908;
	streamXString = &streamWeaponDef->weaponField_908;
	outXString = &outWeaponDef->weaponField_908;
	Save_XString( false );
	varfloat = varWeaponDef->fOOPosAnimLength;
	streamfloat = streamWeaponDef->fOOPosAnimLength;
	outfloat = outWeaponDef->fOOPosAnimLength;
	Save_floatArray( false, 2 );
	varint = &varWeaponDef->weaponField_914;
	streamint = &streamWeaponDef->weaponField_914;
	outint = &outWeaponDef->weaponField_914;
	Save_int( false );
	varint = &varWeaponDef->weaponField_918;
	streamint = &streamWeaponDef->weaponField_918;
	outint = &outWeaponDef->weaponField_918;
	Save_int( false );
	varfloat = &varWeaponDef->fMaxDamageRange;
	streamfloat = &streamWeaponDef->fMaxDamageRange;
	outfloat = &outWeaponDef->fMaxDamageRange;
	Save_float( false );
	varfloat = &varWeaponDef->fMinDamageRange;
	streamfloat = &streamWeaponDef->fMinDamageRange;
	outfloat = &outWeaponDef->fMinDamageRange;
	Save_float( false );
	varfloat = &varWeaponDef->destabilizationRateTime;
	streamfloat = &streamWeaponDef->destabilizationRateTime;
	outfloat = &outWeaponDef->destabilizationRateTime;
	Save_float( false );
	varfloat = &varWeaponDef->destabilizationCurvatureMax;
	streamfloat = &streamWeaponDef->destabilizationCurvatureMax;
	outfloat = &outWeaponDef->destabilizationCurvatureMax;
	Save_float( false );
	varint = &varWeaponDef->weaponField_92C;
	streamint = &streamWeaponDef->weaponField_92C;
	outint = &outWeaponDef->weaponField_92C;
	Save_int( false );
	varfloat = varWeaponDef->weaponField_930;
	streamfloat = streamWeaponDef->weaponField_930;
	outfloat = outWeaponDef->weaponField_930;
	Save_floatArray( false, 19 );
	varXString = &varWeaponDef->fireRumble;
	streamXString = &streamWeaponDef->fireRumble;
	outXString = &outWeaponDef->fireRumble;
	Save_XString( false );
	varXString = &varWeaponDef->meleeImpactRumble;
	streamXString = &streamWeaponDef->meleeImpactRumble;
	outXString = &outWeaponDef->meleeImpactRumble;
	Save_XString( false );
	varfloat = &varWeaponDef->weaponField_984;
	streamfloat = &streamWeaponDef->weaponField_984;
	outfloat = &outWeaponDef->weaponField_984;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_988;
	streamfloat = &streamWeaponDef->weaponField_988;
	outfloat = &outWeaponDef->weaponField_988;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_98C;
	streamfloat = &streamWeaponDef->weaponField_98C;
	outfloat = &outWeaponDef->weaponField_98C;
	Save_float( false );
	varfloat = &varWeaponDef->weaponField_990;
	streamfloat = &streamWeaponDef->weaponField_990;
	outfloat = &outWeaponDef->weaponField_990;
	Save_float( false );
	varXString = &varWeaponDef->flameTableFirstPerson;
	streamXString = &streamWeaponDef->flameTableFirstPerson;
	outXString = &outWeaponDef->flameTableFirstPerson;
	Save_XString( false );
	varXString = &varWeaponDef->flameTableThirdPerson;
	streamXString = &streamWeaponDef->flameTableThirdPerson;
	outXString = &outWeaponDef->flameTableThirdPerson;
	Save_XString( false );
	if ( varWeaponDef->flameTableFirstPersonPtr )
	{
		outWeaponDef->flameTableFirstPersonPtr = reinterpret_cast< flameTable * >( DB_FindStreamData( varWeaponDef->flameTableFirstPersonPtr ) );
		assert( outWeaponDef->flameTableFirstPersonPtr != reinterpret_cast< flameTable * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->flameTableFirstPersonPtr )
		{
			outWeaponDef->flameTableFirstPersonPtr = AllocSave_flameTable();
			varflameTable = varWeaponDef->flameTableFirstPersonPtr;
			streamflameTable = outWeaponDef->flameTableFirstPersonPtr;
			DB_AddStreamPointer( varWeaponDef->flameTableFirstPersonPtr, outWeaponDef->flameTableFirstPersonPtr );
			outWeaponDef->flameTableFirstPersonPtr = reinterpret_cast< flameTable * >( 0xFFFFFFFF );
			Save_flameTable( true );
		}
	}
	if ( varWeaponDef->flameTableThirdPersonPtr )
	{
		outWeaponDef->flameTableThirdPersonPtr = reinterpret_cast< flameTable * >( DB_FindStreamData( varWeaponDef->flameTableThirdPersonPtr ) );
		assert( outWeaponDef->flameTableThirdPersonPtr != reinterpret_cast< flameTable * >( 0xFFFFFFFF ) );
		if ( !outWeaponDef->flameTableThirdPersonPtr )
		{
			outWeaponDef->flameTableThirdPersonPtr = AllocSave_flameTable();
			varflameTable = varWeaponDef->flameTableThirdPersonPtr;
			streamflameTable = outWeaponDef->flameTableThirdPersonPtr;
			DB_AddStreamPointer( varWeaponDef->flameTableThirdPersonPtr, outWeaponDef->flameTableThirdPersonPtr );
			outWeaponDef->flameTableThirdPersonPtr = reinterpret_cast< flameTable * >( 0xFFFFFFFF );
			Save_flameTable( true );
		}
	}
	varFxEffectDefHandle = &varWeaponDef->weaponField_9A4;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_9A4;
	outFxEffectDefHandle = &outWeaponDef->weaponField_9A4;
	Save_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_9A8;
	streamFxEffectDefHandle = &streamWeaponDef->weaponField_9A8;
	outFxEffectDefHandle = &outWeaponDef->weaponField_9A8;
	Save_FxEffectDefHandle( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_WeaponDefPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varWeaponDefPtr, sizeof( WeaponDef * ), (void **)&outWeaponDefPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varWeaponDefPtr )
	{
		*outWeaponDefPtr = reinterpret_cast< WeaponDef * >( DB_FindStreamData( *varWeaponDefPtr ) );
		assert( *outWeaponDefPtr != reinterpret_cast< WeaponDef * >( 0xFFFFFFFF ) );
		if ( !*outWeaponDefPtr )
		{
			*outWeaponDefPtr = AllocSave_WeaponDef();
			varWeaponDef = *varWeaponDefPtr;
			streamWeaponDef = *outWeaponDefPtr;
			DB_AddStreamData( *varWeaponDefPtr, DB_ConvertPointerToAlias( streamWeaponDefPtr, reinterpret_cast< unsigned int * >( outWeaponDefPtr ) ) );
			Save_WeaponDef( true );
		}
	}
	DB_PopStreamPos();
}

void Mark_WeaponDef( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeaponDef, sizeof( WeaponDef ) );
	varXString = &varWeaponDef->szInternalName;
	Mark_XString( false );
	varXString = &varWeaponDef->szDisplayName;
	Mark_XString( false );
	varXString = &varWeaponDef->szOverlayName;
	Mark_XString( false );
	varXModelPtr = varWeaponDef->gunXModel;
	Mark_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->handXModel;
	Mark_XModelPtr( false );
	varXString = varWeaponDef->szXAnims;
	Mark_XStringArray( false, 35 );
	varXString = &varWeaponDef->szModeName;
	Mark_XString( false );
	varScriptString = varWeaponDef->hideTags;
	Mark_ScriptStringArray( false, 8 );
	varScriptString = varWeaponDef->notetrackSoundMapKeys;
	Mark_ScriptStringArray( false, 20 );
	varScriptString = varWeaponDef->notetrackSoundMapValues;
	Mark_ScriptStringArray( false, 20 );
	varFxEffectDefHandle = &varWeaponDef->weaponField_17C;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_180;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->pickupSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_188;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->ammoPickupSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_190;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_194;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_198;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_19C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1A0;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1A4;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1A8;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1AC;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1B0;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1B4;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1B8;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1BC;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->emptyFireSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1C4;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1C8;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1CC;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1D0;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1D4;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1D8;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1DC;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1E0;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1E4;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1E8;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1EC;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1F0;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1F4;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1F8;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_1FC;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_200;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_204;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_208;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_20C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_210;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_214;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_218;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_21C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_220;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_224;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_228;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_22C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_230;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_234;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_238;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_23C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_240;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_244;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_248;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_24C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->raiseSound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_254;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_258;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_25C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->putawaySound;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_264;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_268;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_26C;
	Mark_snd_alias_list_name( false );
	if ( varWeaponDef->bounceSound )
	{
		if ( !DB_FindStreamData( varWeaponDef->bounceSound ) )
		{
			varsnd_alias_list_name = varWeaponDef->bounceSound;
			DB_AddStreamData( varWeaponDef->bounceSound, 0xFFFFFFFF );
			Mark_snd_alias_list_nameArray( true, 31 );
		}
	}
	varXString = &varWeaponDef->weaponField_274;
	Mark_XString( false );
	varXString = &varWeaponDef->weaponField_278;
	Mark_XString( false );
	varXString = &varWeaponDef->weaponField_27C;
	Mark_XString( false );
	varFxEffectDefHandle = &varWeaponDef->viewShellEjectEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldShellEjectEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->viewLastShotEjectEffect;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->worldLastShotEjectEffect;
	Mark_FxEffectDefHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_29C;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_2A0;
	Mark_MaterialHandle( false );
	varXModelPtr = varWeaponDef->weaponField_384;
	Mark_XModelPtrArray( false, 16 );
	varXModelPtr = &varWeaponDef->weaponField_3C4;
	Mark_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3C8;
	Mark_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3CC;
	Mark_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3D0;
	Mark_XModelPtr( false );
	varXModelPtr = &varWeaponDef->weaponField_3D4;
	Mark_XModelPtr( false );
	varMaterialHandle = &varWeaponDef->weaponField_3D8;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_3E0;
	Mark_MaterialHandle( false );
	varXString = &varWeaponDef->szAmmoName;
	Mark_XString( false );
	varXString = &varWeaponDef->szClipName;
	Mark_XString( false );
	varXString = &varWeaponDef->weaponField_410;
	Mark_XString( false );
	varMaterialHandle = &varWeaponDef->weaponField_51C;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_520;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_610;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varWeaponDef->weaponField_61C;
	Mark_MaterialHandle( false );
	varXString = &varWeaponDef->weaponField_638;
	Mark_XString( false );
	varXModelPtr = &varWeaponDef->weaponField_680;
	Mark_XModelPtr( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_688;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_690;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_694;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_698;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_69C;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_6A0;
	Mark_snd_alias_list_name( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_7BC;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_7D8;
	Mark_FxEffectDefHandle( false );
	varsnd_alias_list_name = &varWeaponDef->weaponField_7DC;
	Mark_snd_alias_list_name( false );
	varXString = &varWeaponDef->accuracyGraphName[0];
	Mark_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[0] )
	{
		if ( !DB_FindStreamData( varWeaponDef->accuracyGraphKnots[0] ) )
		{
			varvec2_t = varWeaponDef->accuracyGraphKnots[0];
			DB_AddStreamData( varWeaponDef->accuracyGraphKnots[0], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[0] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[0] )
	{
		if ( !DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[0] ) )
		{
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[0];
			DB_AddStreamData( varWeaponDef->originalAccuracyGraphKnots[0], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[0] );
		}
	}
	varXString = &varWeaponDef->accuracyGraphName[1];
	Mark_XString( false );
	if ( varWeaponDef->accuracyGraphKnots[1] )
	{
		if ( !DB_FindStreamData( varWeaponDef->accuracyGraphKnots[1] ) )
		{
			varvec2_t = varWeaponDef->accuracyGraphKnots[1];
			DB_AddStreamData( varWeaponDef->accuracyGraphKnots[1], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[1] );
		}
	}
	if ( varWeaponDef->originalAccuracyGraphKnots[1] )
	{
		if ( !DB_FindStreamData( varWeaponDef->originalAccuracyGraphKnots[1] ) )
		{
			varvec2_t = varWeaponDef->originalAccuracyGraphKnots[1];
			DB_AddStreamData( varWeaponDef->originalAccuracyGraphKnots[1], 0xFFFFFFFF );
			Mark_vec2_tArray( true, varWeaponDef->accuracyGraphKnotCount[1] );
		}
	}
	varXString = &varWeaponDef->weaponField_8F0;
	Mark_XString( false );
	varXString = &varWeaponDef->weaponField_8F4;
	Mark_XString( false );
	varXString = &varWeaponDef->weaponField_908;
	Mark_XString( false );
	varXString = &varWeaponDef->fireRumble;
	Mark_XString( false );
	varXString = &varWeaponDef->meleeImpactRumble;
	Mark_XString( false );
	varXString = &varWeaponDef->flameTableFirstPerson;
	Mark_XString( false );
	varXString = &varWeaponDef->flameTableThirdPerson;
	Mark_XString( false );
	if ( varWeaponDef->flameTableFirstPersonPtr )
	{
		if ( !DB_FindStreamData( varWeaponDef->flameTableFirstPersonPtr ) )
		{
			varflameTable = varWeaponDef->flameTableFirstPersonPtr;
			DB_AddStreamData( varWeaponDef->flameTableFirstPersonPtr, 0xFFFFFFFF );
			Mark_flameTable( true );
		}
	}
	if ( varWeaponDef->flameTableThirdPersonPtr )
	{
		if ( !DB_FindStreamData( varWeaponDef->flameTableThirdPersonPtr ) )
		{
			varflameTable = varWeaponDef->flameTableThirdPersonPtr;
			DB_AddStreamData( varWeaponDef->flameTableThirdPersonPtr, 0xFFFFFFFF );
			Mark_flameTable( true );
		}
	}
	varFxEffectDefHandle = &varWeaponDef->weaponField_9A4;
	Mark_FxEffectDefHandle( false );
	varFxEffectDefHandle = &varWeaponDef->weaponField_9A8;
	Mark_FxEffectDefHandle( false );
}

void Mark_WeaponDefPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeaponDefPtr, sizeof( WeaponDef * ) );
	if ( *varWeaponDefPtr )
	{
		if ( !DB_FindStreamData( *varWeaponDefPtr ) )
		{
			varWeaponDef = *varWeaponDefPtr;
			DB_AddStreamData( *varWeaponDefPtr, 0xFFFFFFFF );
			Mark_WeaponDef( true );
		}
	}
}

void Save_flameTable( bool atStreamStart )
{
	DB_AddStreamPointer( varflameTable, streamflameTable );
	Save_Stream( atStreamStart, varflameTable, sizeof( flameTable ), (void **)&outflameTable );
	varfloat = &varflameTable->flameParam0;
	streamfloat = &streamflameTable->flameParam0;
	outfloat = &outflameTable->flameParam0;
	Save_float( false );
	varfloat = &varflameTable->flameParam1;
	streamfloat = &streamflameTable->flameParam1;
	outfloat = &outflameTable->flameParam1;
	Save_float( false );
	varfloat = &varflameTable->flameParam2;
	streamfloat = &streamflameTable->flameParam2;
	outfloat = &outflameTable->flameParam2;
	Save_float( false );
	varfloat = &varflameTable->flameParam3;
	streamfloat = &streamflameTable->flameParam3;
	outfloat = &outflameTable->flameParam3;
	Save_float( false );
	varfloat = &varflameTable->flameParam4;
	streamfloat = &streamflameTable->flameParam4;
	outfloat = &outflameTable->flameParam4;
	Save_float( false );
	varfloat = &varflameTable->flameParam5;
	streamfloat = &streamflameTable->flameParam5;
	outfloat = &outflameTable->flameParam5;
	Save_float( false );
	varfloat = &varflameTable->flameParam6;
	streamfloat = &streamflameTable->flameParam6;
	outfloat = &outflameTable->flameParam6;
	Save_float( false );
	varfloat = &varflameTable->flameParam7;
	streamfloat = &streamflameTable->flameParam7;
	outfloat = &outflameTable->flameParam7;
	Save_float( false );
	varfloat = &varflameTable->flameParam8;
	streamfloat = &streamflameTable->flameParam8;
	outfloat = &outflameTable->flameParam8;
	Save_float( false );
	varfloat = &varflameTable->flameParam9;
	streamfloat = &streamflameTable->flameParam9;
	outfloat = &outflameTable->flameParam9;
	Save_float( false );
	varfloat = &varflameTable->flameParam10;
	streamfloat = &streamflameTable->flameParam10;
	outfloat = &outflameTable->flameParam10;
	Save_float( false );
	varfloat = &varflameTable->flameParam11;
	streamfloat = &streamflameTable->flameParam11;
	outfloat = &outflameTable->flameParam11;
	Save_float( false );
	varfloat = &varflameTable->flameParam12;
	streamfloat = &streamflameTable->flameParam12;
	outfloat = &outflameTable->flameParam12;
	Save_float( false );
	varfloat = &varflameTable->flameParam13;
	streamfloat = &streamflameTable->flameParam13;
	outfloat = &outflameTable->flameParam13;
	Save_float( false );
	varfloat = &varflameTable->flameParam14;
	streamfloat = &streamflameTable->flameParam14;
	outfloat = &outflameTable->flameParam14;
	Save_float( false );
	varfloat = &varflameTable->flameParam15;
	streamfloat = &streamflameTable->flameParam15;
	outfloat = &outflameTable->flameParam15;
	Save_float( false );
	varfloat = &varflameTable->flameParam16;
	streamfloat = &streamflameTable->flameParam16;
	outfloat = &outflameTable->flameParam16;
	Save_float( false );
	varfloat = &varflameTable->flameParam17;
	streamfloat = &streamflameTable->flameParam17;
	outfloat = &outflameTable->flameParam17;
	Save_float( false );
	varfloat = &varflameTable->flameParam18;
	streamfloat = &streamflameTable->flameParam18;
	outfloat = &outflameTable->flameParam18;
	Save_float( false );
	varfloat = &varflameTable->flameParam19;
	streamfloat = &streamflameTable->flameParam19;
	outfloat = &outflameTable->flameParam19;
	Save_float( false );
	varfloat = &varflameTable->flameParam20;
	streamfloat = &streamflameTable->flameParam20;
	outfloat = &outflameTable->flameParam20;
	Save_float( false );
	varfloat = &varflameTable->flameParam21;
	streamfloat = &streamflameTable->flameParam21;
	outfloat = &outflameTable->flameParam21;
	Save_float( false );
	varfloat = &varflameTable->flameParam22;
	streamfloat = &streamflameTable->flameParam22;
	outfloat = &outflameTable->flameParam22;
	Save_float( false );
	varfloat = &varflameTable->flameParam23;
	streamfloat = &streamflameTable->flameParam23;
	outfloat = &outflameTable->flameParam23;
	Save_float( false );
	varfloat = &varflameTable->flameParam24;
	streamfloat = &streamflameTable->flameParam24;
	outfloat = &outflameTable->flameParam24;
	Save_float( false );
	varfloat = &varflameTable->flameParam25;
	streamfloat = &streamflameTable->flameParam25;
	outfloat = &outflameTable->flameParam25;
	Save_float( false );
	varfloat = &varflameTable->flameParam26;
	streamfloat = &streamflameTable->flameParam26;
	outfloat = &outflameTable->flameParam26;
	Save_float( false );
	varfloat = &varflameTable->flameParam27;
	streamfloat = &streamflameTable->flameParam27;
	outfloat = &outflameTable->flameParam27;
	Save_float( false );
	varfloat = &varflameTable->flameParam28;
	streamfloat = &streamflameTable->flameParam28;
	outfloat = &outflameTable->flameParam28;
	Save_float( false );
	varfloat = &varflameTable->flameParam29;
	streamfloat = &streamflameTable->flameParam29;
	outfloat = &outflameTable->flameParam29;
	Save_float( false );
	varfloat = &varflameTable->flameParam30;
	streamfloat = &streamflameTable->flameParam30;
	outfloat = &outflameTable->flameParam30;
	Save_float( false );
	varfloat = &varflameTable->flameParam31;
	streamfloat = &streamflameTable->flameParam31;
	outfloat = &outflameTable->flameParam31;
	Save_float( false );
	varfloat = &varflameTable->flameParam32;
	streamfloat = &streamflameTable->flameParam32;
	outfloat = &outflameTable->flameParam32;
	Save_float( false );
	varfloat = &varflameTable->flameParam33;
	streamfloat = &streamflameTable->flameParam33;
	outfloat = &outflameTable->flameParam33;
	Save_float( false );
	varfloat = &varflameTable->flameParam34;
	streamfloat = &streamflameTable->flameParam34;
	outfloat = &outflameTable->flameParam34;
	Save_float( false );
	varfloat = &varflameTable->flameParam35;
	streamfloat = &streamflameTable->flameParam35;
	outfloat = &outflameTable->flameParam35;
	Save_float( false );
	varfloat = &varflameTable->flameParam36;
	streamfloat = &streamflameTable->flameParam36;
	outfloat = &outflameTable->flameParam36;
	Save_float( false );
	varfloat = &varflameTable->flameParam37;
	streamfloat = &streamflameTable->flameParam37;
	outfloat = &outflameTable->flameParam37;
	Save_float( false );
	varfloat = &varflameTable->flameParam38;
	streamfloat = &streamflameTable->flameParam38;
	outfloat = &outflameTable->flameParam38;
	Save_float( false );
	varfloat = &varflameTable->flameParam39;
	streamfloat = &streamflameTable->flameParam39;
	outfloat = &outflameTable->flameParam39;
	Save_float( false );
	varfloat = &varflameTable->flameParam40;
	streamfloat = &streamflameTable->flameParam40;
	outfloat = &outflameTable->flameParam40;
	Save_float( false );
	varfloat = &varflameTable->flameParam41;
	streamfloat = &streamflameTable->flameParam41;
	outfloat = &outflameTable->flameParam41;
	Save_float( false );
	varfloat = &varflameTable->flameParam42;
	streamfloat = &streamflameTable->flameParam42;
	outfloat = &outflameTable->flameParam42;
	Save_float( false );
	varfloat = &varflameTable->flameParam43;
	streamfloat = &streamflameTable->flameParam43;
	outfloat = &outflameTable->flameParam43;
	Save_float( false );
	varfloat = &varflameTable->flameParam44;
	streamfloat = &streamflameTable->flameParam44;
	outfloat = &outflameTable->flameParam44;
	Save_float( false );
	varfloat = &varflameTable->flameParam45;
	streamfloat = &streamflameTable->flameParam45;
	outfloat = &outflameTable->flameParam45;
	Save_float( false );
	varfloat = &varflameTable->flameParam46;
	streamfloat = &streamflameTable->flameParam46;
	outfloat = &outflameTable->flameParam46;
	Save_float( false );
	varfloat = &varflameTable->flameParam47;
	streamfloat = &streamflameTable->flameParam47;
	outfloat = &outflameTable->flameParam47;
	Save_float( false );
	varfloat = &varflameTable->flameParam48;
	streamfloat = &streamflameTable->flameParam48;
	outfloat = &outflameTable->flameParam48;
	Save_float( false );
	varfloat = &varflameTable->flameParam49;
	streamfloat = &streamflameTable->flameParam49;
	outfloat = &outflameTable->flameParam49;
	Save_float( false );
	varfloat = &varflameTable->flameParam50;
	streamfloat = &streamflameTable->flameParam50;
	outfloat = &outflameTable->flameParam50;
	Save_float( false );
	varfloat = &varflameTable->flameParam51;
	streamfloat = &streamflameTable->flameParam51;
	outfloat = &outflameTable->flameParam51;
	Save_float( false );
	varfloat = &varflameTable->flameParam52;
	streamfloat = &streamflameTable->flameParam52;
	outfloat = &outflameTable->flameParam52;
	Save_float( false );
	varfloat = &varflameTable->flameParam53;
	streamfloat = &streamflameTable->flameParam53;
	outfloat = &outflameTable->flameParam53;
	Save_float( false );
	varfloat = &varflameTable->flameParam54;
	streamfloat = &streamflameTable->flameParam54;
	outfloat = &outflameTable->flameParam54;
	Save_float( false );
	varfloat = &varflameTable->flameParam55;
	streamfloat = &streamflameTable->flameParam55;
	outfloat = &outflameTable->flameParam55;
	Save_float( false );
	varfloat = &varflameTable->flameParam56;
	streamfloat = &streamflameTable->flameParam56;
	outfloat = &outflameTable->flameParam56;
	Save_float( false );
	varfloat = &varflameTable->flameParam57;
	streamfloat = &streamflameTable->flameParam57;
	outfloat = &outflameTable->flameParam57;
	Save_float( false );
	varfloat = &varflameTable->flameParam58;
	streamfloat = &streamflameTable->flameParam58;
	outfloat = &outflameTable->flameParam58;
	Save_float( false );
	varfloat = &varflameTable->flameParam59;
	streamfloat = &streamflameTable->flameParam59;
	outfloat = &outflameTable->flameParam59;
	Save_float( false );
	varfloat = &varflameTable->flameParam60;
	streamfloat = &streamflameTable->flameParam60;
	outfloat = &outflameTable->flameParam60;
	Save_float( false );
	varfloat = &varflameTable->flameParam61;
	streamfloat = &streamflameTable->flameParam61;
	outfloat = &outflameTable->flameParam61;
	Save_float( false );
	varfloat = &varflameTable->flameParam62;
	streamfloat = &streamflameTable->flameParam62;
	outfloat = &outflameTable->flameParam62;
	Save_float( false );
	varfloat = &varflameTable->flameParam63;
	streamfloat = &streamflameTable->flameParam63;
	outfloat = &outflameTable->flameParam63;
	Save_float( false );
	varfloat = &varflameTable->flameParam64;
	streamfloat = &streamflameTable->flameParam64;
	outfloat = &outflameTable->flameParam64;
	Save_float( false );
	varfloat = &varflameTable->flameParam65;
	streamfloat = &streamflameTable->flameParam65;
	outfloat = &outflameTable->flameParam65;
	Save_float( false );
	varfloat = &varflameTable->flameParam66;
	streamfloat = &streamflameTable->flameParam66;
	outfloat = &outflameTable->flameParam66;
	Save_float( false );
	varfloat = &varflameTable->flameParam67;
	streamfloat = &streamflameTable->flameParam67;
	outfloat = &outflameTable->flameParam67;
	Save_float( false );
	varfloat = &varflameTable->flameParam68;
	streamfloat = &streamflameTable->flameParam68;
	outfloat = &outflameTable->flameParam68;
	Save_float( false );
	varfloat = &varflameTable->flameParam69;
	streamfloat = &streamflameTable->flameParam69;
	outfloat = &outflameTable->flameParam69;
	Save_float( false );
	varfloat = &varflameTable->flameParam70;
	streamfloat = &streamflameTable->flameParam70;
	outfloat = &outflameTable->flameParam70;
	Save_float( false );
	varfloat = &varflameTable->flameParam71;
	streamfloat = &streamflameTable->flameParam71;
	outfloat = &outflameTable->flameParam71;
	Save_float( false );
	varfloat = &varflameTable->flameParam72;
	streamfloat = &streamflameTable->flameParam72;
	outfloat = &outflameTable->flameParam72;
	Save_float( false );
	varfloat = &varflameTable->flameParam73;
	streamfloat = &streamflameTable->flameParam73;
	outfloat = &outflameTable->flameParam73;
	Save_float( false );
	varfloat = &varflameTable->flameParam74;
	streamfloat = &streamflameTable->flameParam74;
	outfloat = &outflameTable->flameParam74;
	Save_float( false );
	varfloat = &varflameTable->flameParam75;
	streamfloat = &streamflameTable->flameParam75;
	outfloat = &outflameTable->flameParam75;
	Save_float( false );
	varfloat = &varflameTable->flameParam76;
	streamfloat = &streamflameTable->flameParam76;
	outfloat = &outflameTable->flameParam76;
	Save_float( false );
	varfloat = &varflameTable->flameParam77;
	streamfloat = &streamflameTable->flameParam77;
	outfloat = &outflameTable->flameParam77;
	Save_float( false );
	varfloat = &varflameTable->flameParam78;
	streamfloat = &streamflameTable->flameParam78;
	outfloat = &outflameTable->flameParam78;
	Save_float( false );
	varfloat = &varflameTable->flameParam79;
	streamfloat = &streamflameTable->flameParam79;
	outfloat = &outflameTable->flameParam79;
	Save_float( false );
	varfloat = &varflameTable->flameParam80;
	streamfloat = &streamflameTable->flameParam80;
	outfloat = &outflameTable->flameParam80;
	Save_float( false );
	varfloat = &varflameTable->flameParam81;
	streamfloat = &streamflameTable->flameParam81;
	outfloat = &outflameTable->flameParam81;
	Save_float( false );
	varfloat = &varflameTable->flameParam82;
	streamfloat = &streamflameTable->flameParam82;
	outfloat = &outflameTable->flameParam82;
	Save_float( false );
	varfloat = &varflameTable->flameParam83;
	streamfloat = &streamflameTable->flameParam83;
	outfloat = &outflameTable->flameParam83;
	Save_float( false );
	varfloat = &varflameTable->flameParam84;
	streamfloat = &streamflameTable->flameParam84;
	outfloat = &outflameTable->flameParam84;
	Save_float( false );
	varfloat = &varflameTable->flameParam85;
	streamfloat = &streamflameTable->flameParam85;
	outfloat = &outflameTable->flameParam85;
	Save_float( false );
	varfloat = &varflameTable->flameParam86;
	streamfloat = &streamflameTable->flameParam86;
	outfloat = &outflameTable->flameParam86;
	Save_float( false );
	varfloat = &varflameTable->flameParam87;
	streamfloat = &streamflameTable->flameParam87;
	outfloat = &outflameTable->flameParam87;
	Save_float( false );
	varfloat = &varflameTable->flameParam88;
	streamfloat = &streamflameTable->flameParam88;
	outfloat = &outflameTable->flameParam88;
	Save_float( false );
	varfloat = &varflameTable->flameParam89;
	streamfloat = &streamflameTable->flameParam89;
	outfloat = &outflameTable->flameParam89;
	Save_float( false );
	varfloat = &varflameTable->flameParam90;
	streamfloat = &streamflameTable->flameParam90;
	outfloat = &outflameTable->flameParam90;
	Save_float( false );
	varfloat = &varflameTable->flameParam91;
	streamfloat = &streamflameTable->flameParam91;
	outfloat = &outflameTable->flameParam91;
	Save_float( false );
	varfloat = &varflameTable->flameParam92;
	streamfloat = &streamflameTable->flameParam92;
	outfloat = &outflameTable->flameParam92;
	Save_float( false );
	varfloat = &varflameTable->flameParam93;
	streamfloat = &streamflameTable->flameParam93;
	outfloat = &outflameTable->flameParam93;
	Save_float( false );
	varfloat = &varflameTable->flameParam94;
	streamfloat = &streamflameTable->flameParam94;
	outfloat = &outflameTable->flameParam94;
	Save_float( false );
	varfloat = &varflameTable->flameParam95;
	streamfloat = &streamflameTable->flameParam95;
	outfloat = &outflameTable->flameParam95;
	Save_float( false );
	varfloat = &varflameTable->flameParam96;
	streamfloat = &streamflameTable->flameParam96;
	outfloat = &outflameTable->flameParam96;
	Save_float( false );
	varfloat = &varflameTable->flameParam97;
	streamfloat = &streamflameTable->flameParam97;
	outfloat = &outflameTable->flameParam97;
	Save_float( false );
	varfloat = &varflameTable->flameParam98;
	streamfloat = &streamflameTable->flameParam98;
	outfloat = &outflameTable->flameParam98;
	Save_float( false );
	varfloat = &varflameTable->flameParam99;
	streamfloat = &streamflameTable->flameParam99;
	outfloat = &outflameTable->flameParam99;
	Save_float( false );
	varfloat = &varflameTable->flameParam100;
	streamfloat = &streamflameTable->flameParam100;
	outfloat = &outflameTable->flameParam100;
	Save_float( false );
	varfloat = &varflameTable->flameParam101;
	streamfloat = &streamflameTable->flameParam101;
	outfloat = &outflameTable->flameParam101;
	Save_float( false );
	varfloat = &varflameTable->flameParam102;
	streamfloat = &streamflameTable->flameParam102;
	outfloat = &outflameTable->flameParam102;
	Save_float( false );
	varfloat = &varflameTable->flameParam103;
	streamfloat = &streamflameTable->flameParam103;
	outfloat = &outflameTable->flameParam103;
	Save_float( false );
	varfloat = &varflameTable->flameParam104;
	streamfloat = &streamflameTable->flameParam104;
	outfloat = &outflameTable->flameParam104;
	Save_float( false );
	varfloat = &varflameTable->flameParam105;
	streamfloat = &streamflameTable->flameParam105;
	outfloat = &outflameTable->flameParam105;
	Save_float( false );
	varXString = &varflameTable->name;
	streamXString = &streamflameTable->name;
	outXString = &outflameTable->name;
	Save_XString( false );
	varMaterialHandle = &varflameTable->flameMaterial0;
	streamMaterialHandle = &streamflameTable->flameMaterial0;
	outMaterialHandle = &outflameTable->flameMaterial0;
	Save_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial1;
	streamMaterialHandle = &streamflameTable->flameMaterial1;
	outMaterialHandle = &outflameTable->flameMaterial1;
	Save_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial2;
	streamMaterialHandle = &streamflameTable->flameMaterial2;
	outMaterialHandle = &outflameTable->flameMaterial2;
	Save_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial3;
	streamMaterialHandle = &streamflameTable->flameMaterial3;
	outMaterialHandle = &outflameTable->flameMaterial3;
	Save_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial4;
	streamMaterialHandle = &streamflameTable->flameMaterial4;
	outMaterialHandle = &outflameTable->flameMaterial4;
	Save_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial5;
	streamMaterialHandle = &streamflameTable->flameMaterial5;
	outMaterialHandle = &outflameTable->flameMaterial5;
	Save_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial6;
	streamMaterialHandle = &streamflameTable->flameMaterial6;
	outMaterialHandle = &outflameTable->flameMaterial6;
	Save_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial7;
	streamMaterialHandle = &streamflameTable->flameMaterial7;
	outMaterialHandle = &outflameTable->flameMaterial7;
	Save_MaterialHandle( false );
	varsnd_alias_list_name = &varflameTable->flameSound0;
	streamsnd_alias_list_name = &streamflameTable->flameSound0;
	outsnd_alias_list_name = &outflameTable->flameSound0;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varflameTable->flameSound1;
	streamsnd_alias_list_name = &streamflameTable->flameSound1;
	outsnd_alias_list_name = &outflameTable->flameSound1;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varflameTable->flameSound2;
	streamsnd_alias_list_name = &streamflameTable->flameSound2;
	outsnd_alias_list_name = &outflameTable->flameSound2;
	Save_snd_alias_list_name( false );
	varsnd_alias_list_name = &varflameTable->flameSound3;
	streamsnd_alias_list_name = &streamflameTable->flameSound3;
	outsnd_alias_list_name = &outflameTable->flameSound3;
	Save_snd_alias_list_name( false );
}

void Mark_flameTable( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varflameTable, sizeof( flameTable ) );
	varXString = &varflameTable->name;
	Mark_XString( false );
	varMaterialHandle = &varflameTable->flameMaterial0;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial1;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial2;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial3;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial4;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial5;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial6;
	Mark_MaterialHandle( false );
	varMaterialHandle = &varflameTable->flameMaterial7;
	Mark_MaterialHandle( false );
	varsnd_alias_list_name = &varflameTable->flameSound0;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varflameTable->flameSound1;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varflameTable->flameSound2;
	Mark_snd_alias_list_name( false );
	varsnd_alias_list_name = &varflameTable->flameSound3;
	Mark_snd_alias_list_name( false );
}

static void Save_weapClass_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapClass_t, sizeof( weapClass_t ), (void **)&outweapClass_t );
	Save_weapClass_tEndian( varweapClass_t, outweapClass_t );
}

static void Save_ImpactType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varImpactType, sizeof( ImpactType ), (void **)&outImpactType );
	Save_ImpactTypeEndian( varImpactType, outImpactType );
}

static void Save_weapInventoryType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapInventoryType_t, sizeof( weapInventoryType_t ), (void **)&outweapInventoryType_t );
	Save_weapInventoryType_tEndian( varweapInventoryType_t, outweapInventoryType_t );
}

static void Save_weapFireType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapFireType_t, sizeof( weapFireType_t ), (void **)&outweapFireType_t );
	Save_weapFireType_tEndian( varweapFireType_t, outweapFireType_t );
}

static void Save_OffhandClass( bool atStreamStart )
{
	Save_Stream( atStreamStart, varOffhandClass, sizeof( OffhandClass ), (void **)&outOffhandClass );
	Save_OffhandClassEndian( varOffhandClass, outOffhandClass );
}

static void Save_activeReticleType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varactiveReticleType_t, sizeof( activeReticleType_t ), (void **)&outactiveReticleType_t );
	Save_activeReticleType_tEndian( varactiveReticleType_t, outactiveReticleType_t );
}

static void Save_ammoCounterClipType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varammoCounterClipType_t, sizeof( ammoCounterClipType_t ), (void **)&outammoCounterClipType_t );
	Save_ammoCounterClipType_tEndian( varammoCounterClipType_t, outammoCounterClipType_t );
}

static void Save_weapOverlayReticle_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapOverlayReticle_t, sizeof( weapOverlayReticle_t ), (void **)&outweapOverlayReticle_t );
	Save_weapOverlayReticle_tEndian( varweapOverlayReticle_t, outweapOverlayReticle_t );
}

static void Save_WeapStickinessType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varWeapStickinessType, sizeof( WeapStickinessType ), (void **)&outWeapStickinessType );
	Save_WeapStickinessTypeEndian( varWeapStickinessType, outWeapStickinessType );
}

static void Save_guidedMissileType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varguidedMissileType_t, sizeof( guidedMissileType_t ), (void **)&outguidedMissileType_t );
	Save_guidedMissileType_tEndian( varguidedMissileType_t, outguidedMissileType_t );
}

static void Save_weapType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapType_t, sizeof( weapType_t ), (void **)&outweapType_t );
	Save_weapType_tEndian( varweapType_t, outweapType_t );
}

void Save_weapClass_tArray( bool atStreamStart, int count )
{
	weapClass_t *var;
	weapClass_t *stream;
	weapClass_t *out;
	int i;

	Save_Stream( atStreamStart, varweapClass_t, count * sizeof( weapClass_t ), (void **)&outweapClass_t );
	var = varweapClass_t;
	stream = streamweapClass_t;
	out = outweapClass_t;
	for ( i = 0; i < count; ++i )
	{
		varweapClass_t = var;
		streamweapClass_t = stream;
		outweapClass_t = out;
		Save_weapClass_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_PenetrateType( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPenetrateType, sizeof( PenetrateType ), (void **)&outPenetrateType );
	Save_PenetrateTypeEndian( varPenetrateType, outPenetrateType );
}

void Save_ImpactTypeArray( bool atStreamStart, int count )
{
	ImpactType *var;
	ImpactType *stream;
	ImpactType *out;
	int i;

	Save_Stream( atStreamStart, varImpactType, count * sizeof( ImpactType ), (void **)&outImpactType );
	var = varImpactType;
	stream = streamImpactType;
	out = outImpactType;
	for ( i = 0; i < count; ++i )
	{
		varImpactType = var;
		streamImpactType = stream;
		outImpactType = out;
		Save_ImpactType( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weapInventoryType_tArray( bool atStreamStart, int count )
{
	weapInventoryType_t *var;
	weapInventoryType_t *stream;
	weapInventoryType_t *out;
	int i;

	Save_Stream( atStreamStart, varweapInventoryType_t, count * sizeof( weapInventoryType_t ), (void **)&outweapInventoryType_t );
	var = varweapInventoryType_t;
	stream = streamweapInventoryType_t;
	out = outweapInventoryType_t;
	for ( i = 0; i < count; ++i )
	{
		varweapInventoryType_t = var;
		streamweapInventoryType_t = stream;
		outweapInventoryType_t = out;
		Save_weapInventoryType_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weapFireType_tArray( bool atStreamStart, int count )
{
	weapFireType_t *var;
	weapFireType_t *stream;
	weapFireType_t *out;
	int i;

	Save_Stream( atStreamStart, varweapFireType_t, count * sizeof( weapFireType_t ), (void **)&outweapFireType_t );
	var = varweapFireType_t;
	stream = streamweapFireType_t;
	out = outweapFireType_t;
	for ( i = 0; i < count; ++i )
	{
		varweapFireType_t = var;
		streamweapFireType_t = stream;
		outweapFireType_t = out;
		Save_weapFireType_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_weapClipType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapClipType_t, sizeof( weapClipType_t ), (void **)&outweapClipType_t );
	Save_weapClipType_tEndian( varweapClipType_t, outweapClipType_t );
}

void Save_OffhandClassArray( bool atStreamStart, int count )
{
	OffhandClass *var;
	OffhandClass *stream;
	OffhandClass *out;
	int i;

	Save_Stream( atStreamStart, varOffhandClass, count * sizeof( OffhandClass ), (void **)&outOffhandClass );
	var = varOffhandClass;
	stream = streamOffhandClass;
	out = outOffhandClass;
	for ( i = 0; i < count; ++i )
	{
		varOffhandClass = var;
		streamOffhandClass = stream;
		outOffhandClass = out;
		Save_OffhandClass( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_weapStance_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapStance_t, sizeof( weapStance_t ), (void **)&outweapStance_t );
	Save_weapStance_tEndian( varweapStance_t, outweapStance_t );
}

void Save_activeReticleType_tArray( bool atStreamStart, int count )
{
	activeReticleType_t *var;
	activeReticleType_t *stream;
	activeReticleType_t *out;
	int i;

	Save_Stream( atStreamStart, varactiveReticleType_t, count * sizeof( activeReticleType_t ), (void **)&outactiveReticleType_t );
	var = varactiveReticleType_t;
	stream = streamactiveReticleType_t;
	out = outactiveReticleType_t;
	for ( i = 0; i < count; ++i )
	{
		varactiveReticleType_t = var;
		streamactiveReticleType_t = stream;
		outactiveReticleType_t = out;
		Save_activeReticleType_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_weaponIconRatioType_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweaponIconRatioType_t, sizeof( weaponIconRatioType_t ), (void **)&outweaponIconRatioType_t );
	Save_weaponIconRatioType_tEndian( varweaponIconRatioType_t, outweaponIconRatioType_t );
}

void Save_ammoCounterClipType_tArray( bool atStreamStart, int count )
{
	ammoCounterClipType_t *var;
	ammoCounterClipType_t *stream;
	ammoCounterClipType_t *out;
	int i;

	Save_Stream( atStreamStart, varammoCounterClipType_t, count * sizeof( ammoCounterClipType_t ), (void **)&outammoCounterClipType_t );
	var = varammoCounterClipType_t;
	stream = streamammoCounterClipType_t;
	out = outammoCounterClipType_t;
	for ( i = 0; i < count; ++i )
	{
		varammoCounterClipType_t = var;
		streamammoCounterClipType_t = stream;
		outammoCounterClipType_t = out;
		Save_ammoCounterClipType_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weapOverlayReticle_tArray( bool atStreamStart, int count )
{
	weapOverlayReticle_t *var;
	weapOverlayReticle_t *stream;
	weapOverlayReticle_t *out;
	int i;

	Save_Stream( atStreamStart, varweapOverlayReticle_t, count * sizeof( weapOverlayReticle_t ), (void **)&outweapOverlayReticle_t );
	var = varweapOverlayReticle_t;
	stream = streamweapOverlayReticle_t;
	out = outweapOverlayReticle_t;
	for ( i = 0; i < count; ++i )
	{
		varweapOverlayReticle_t = var;
		streamweapOverlayReticle_t = stream;
		outweapOverlayReticle_t = out;
		Save_weapOverlayReticle_t( false );
		++var;
		++stream;
		++out;
	}
}

static void Save_WeapOverlayInteface_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varWeapOverlayInteface_t, sizeof( WeapOverlayInteface_t ), (void **)&outWeapOverlayInteface_t );
	Save_WeapOverlayInteface_tEndian( varWeapOverlayInteface_t, outWeapOverlayInteface_t );
}

static void Save_weapProjExposion_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varweapProjExposion_t, sizeof( weapProjExposion_t ), (void **)&outweapProjExposion_t );
	Save_weapProjExposion_tEndian( varweapProjExposion_t, outweapProjExposion_t );
}

void Save_WeapStickinessTypeArray( bool atStreamStart, int count )
{
	WeapStickinessType *var;
	WeapStickinessType *stream;
	WeapStickinessType *out;
	int i;

	Save_Stream( atStreamStart, varWeapStickinessType, count * sizeof( WeapStickinessType ), (void **)&outWeapStickinessType );
	var = varWeapStickinessType;
	stream = streamWeapStickinessType;
	out = outWeapStickinessType;
	for ( i = 0; i < count; ++i )
	{
		varWeapStickinessType = var;
		streamWeapStickinessType = stream;
		outWeapStickinessType = out;
		Save_WeapStickinessType( false );
		++var;
		++stream;
		++out;
	}
}

void Save_guidedMissileType_tArray( bool atStreamStart, int count )
{
	guidedMissileType_t *var;
	guidedMissileType_t *stream;
	guidedMissileType_t *out;
	int i;

	Save_Stream( atStreamStart, varguidedMissileType_t, count * sizeof( guidedMissileType_t ), (void **)&outguidedMissileType_t );
	var = varguidedMissileType_t;
	stream = streamguidedMissileType_t;
	out = outguidedMissileType_t;
	for ( i = 0; i < count; ++i )
	{
		varguidedMissileType_t = var;
		streamguidedMissileType_t = stream;
		outguidedMissileType_t = out;
		Save_guidedMissileType_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weapType_tArray( bool atStreamStart, int count )
{
	weapType_t *var;
	weapType_t *stream;
	weapType_t *out;
	int i;

	Save_Stream( atStreamStart, varweapType_t, count * sizeof( weapType_t ), (void **)&outweapType_t );
	var = varweapType_t;
	stream = streamweapType_t;
	out = outweapType_t;
	for ( i = 0; i < count; ++i )
	{
		varweapType_t = var;
		streamweapType_t = stream;
		outweapType_t = out;
		Save_weapType_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_PenetrateTypeArray( bool atStreamStart, int count )
{
	PenetrateType *var;
	PenetrateType *stream;
	PenetrateType *out;
	int i;

	Save_Stream( atStreamStart, varPenetrateType, count * sizeof( PenetrateType ), (void **)&outPenetrateType );
	var = varPenetrateType;
	stream = streamPenetrateType;
	out = outPenetrateType;
	for ( i = 0; i < count; ++i )
	{
		varPenetrateType = var;
		streamPenetrateType = stream;
		outPenetrateType = out;
		Save_PenetrateType( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weapClipType_tArray( bool atStreamStart, int count )
{
	weapClipType_t *var;
	weapClipType_t *stream;
	weapClipType_t *out;
	int i;

	Save_Stream( atStreamStart, varweapClipType_t, count * sizeof( weapClipType_t ), (void **)&outweapClipType_t );
	var = varweapClipType_t;
	stream = streamweapClipType_t;
	out = outweapClipType_t;
	for ( i = 0; i < count; ++i )
	{
		varweapClipType_t = var;
		streamweapClipType_t = stream;
		outweapClipType_t = out;
		Save_weapClipType_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weapStance_tArray( bool atStreamStart, int count )
{
	weapStance_t *var;
	weapStance_t *stream;
	weapStance_t *out;
	int i;

	Save_Stream( atStreamStart, varweapStance_t, count * sizeof( weapStance_t ), (void **)&outweapStance_t );
	var = varweapStance_t;
	stream = streamweapStance_t;
	out = outweapStance_t;
	for ( i = 0; i < count; ++i )
	{
		varweapStance_t = var;
		streamweapStance_t = stream;
		outweapStance_t = out;
		Save_weapStance_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weaponIconRatioType_tArray( bool atStreamStart, int count )
{
	weaponIconRatioType_t *var;
	weaponIconRatioType_t *stream;
	weaponIconRatioType_t *out;
	int i;

	Save_Stream( atStreamStart, varweaponIconRatioType_t, count * sizeof( weaponIconRatioType_t ), (void **)&outweaponIconRatioType_t );
	var = varweaponIconRatioType_t;
	stream = streamweaponIconRatioType_t;
	out = outweaponIconRatioType_t;
	for ( i = 0; i < count; ++i )
	{
		varweaponIconRatioType_t = var;
		streamweaponIconRatioType_t = stream;
		outweaponIconRatioType_t = out;
		Save_weaponIconRatioType_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_WeapOverlayInteface_tArray( bool atStreamStart, int count )
{
	WeapOverlayInteface_t *var;
	WeapOverlayInteface_t *stream;
	WeapOverlayInteface_t *out;
	int i;

	Save_Stream( atStreamStart, varWeapOverlayInteface_t, count * sizeof( WeapOverlayInteface_t ), (void **)&outWeapOverlayInteface_t );
	var = varWeapOverlayInteface_t;
	stream = streamWeapOverlayInteface_t;
	out = outWeapOverlayInteface_t;
	for ( i = 0; i < count; ++i )
	{
		varWeapOverlayInteface_t = var;
		streamWeapOverlayInteface_t = stream;
		outWeapOverlayInteface_t = out;
		Save_WeapOverlayInteface_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_weapProjExposion_tArray( bool atStreamStart, int count )
{
	weapProjExposion_t *var;
	weapProjExposion_t *stream;
	weapProjExposion_t *out;
	int i;

	Save_Stream( atStreamStart, varweapProjExposion_t, count * sizeof( weapProjExposion_t ), (void **)&outweapProjExposion_t );
	var = varweapProjExposion_t;
	stream = streamweapProjExposion_t;
	out = outweapProjExposion_t;
	for ( i = 0; i < count; ++i )
	{
		varweapProjExposion_t = var;
		streamweapProjExposion_t = stream;
		outweapProjExposion_t = out;
		Save_weapProjExposion_t( false );
		++var;
		++stream;
		++out;
	}
}

static weapType_t *AllocSave_weapType_t()
{
	return reinterpret_cast< weapType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapType_t, sizeof( weapType_t ) );
}

static void Mark_weapType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapType_t, count * sizeof( weapType_t ) );
}

static weapClass_t *AllocSave_weapClass_t()
{
	return reinterpret_cast< weapClass_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapClass_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapClass_t, sizeof( weapClass_t ) );
}

static void Mark_weapClass_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapClass_t, count * sizeof( weapClass_t ) );
}

static PenetrateType *AllocSave_PenetrateType()
{
	return reinterpret_cast< PenetrateType * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_PenetrateType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPenetrateType, sizeof( PenetrateType ) );
}

static void Mark_PenetrateTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varPenetrateType, count * sizeof( PenetrateType ) );
}

static ImpactType *AllocSave_ImpactType()
{
	return reinterpret_cast< ImpactType * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_ImpactType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varImpactType, sizeof( ImpactType ) );
}

static void Mark_ImpactTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varImpactType, count * sizeof( ImpactType ) );
}

static weapInventoryType_t *AllocSave_weapInventoryType_t()
{
	return reinterpret_cast< weapInventoryType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapInventoryType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapInventoryType_t, sizeof( weapInventoryType_t ) );
}

static void Mark_weapInventoryType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapInventoryType_t, count * sizeof( weapInventoryType_t ) );
}

static weapFireType_t *AllocSave_weapFireType_t()
{
	return reinterpret_cast< weapFireType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapFireType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapFireType_t, sizeof( weapFireType_t ) );
}

static void Mark_weapFireType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapFireType_t, count * sizeof( weapFireType_t ) );
}

static weapClipType_t *AllocSave_weapClipType_t()
{
	return reinterpret_cast< weapClipType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapClipType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapClipType_t, sizeof( weapClipType_t ) );
}

static void Mark_weapClipType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapClipType_t, count * sizeof( weapClipType_t ) );
}

static OffhandClass *AllocSave_OffhandClass()
{
	return reinterpret_cast< OffhandClass * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_OffhandClass( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varOffhandClass, sizeof( OffhandClass ) );
}

static void Mark_OffhandClassArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varOffhandClass, count * sizeof( OffhandClass ) );
}

static weapStance_t *AllocSave_weapStance_t()
{
	return reinterpret_cast< weapStance_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapStance_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapStance_t, sizeof( weapStance_t ) );
}

static void Mark_weapStance_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapStance_t, count * sizeof( weapStance_t ) );
}

static activeReticleType_t *AllocSave_activeReticleType_t()
{
	return reinterpret_cast< activeReticleType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_activeReticleType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varactiveReticleType_t, sizeof( activeReticleType_t ) );
}

static void Mark_activeReticleType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varactiveReticleType_t, count * sizeof( activeReticleType_t ) );
}

static weaponIconRatioType_t *AllocSave_weaponIconRatioType_t()
{
	return reinterpret_cast< weaponIconRatioType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weaponIconRatioType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweaponIconRatioType_t, sizeof( weaponIconRatioType_t ) );
}

static void Mark_weaponIconRatioType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweaponIconRatioType_t, count * sizeof( weaponIconRatioType_t ) );
}

static ammoCounterClipType_t *AllocSave_ammoCounterClipType_t()
{
	return reinterpret_cast< ammoCounterClipType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_ammoCounterClipType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varammoCounterClipType_t, sizeof( ammoCounterClipType_t ) );
}

static void Mark_ammoCounterClipType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varammoCounterClipType_t, count * sizeof( ammoCounterClipType_t ) );
}

static weapOverlayReticle_t *AllocSave_weapOverlayReticle_t()
{
	return reinterpret_cast< weapOverlayReticle_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapOverlayReticle_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapOverlayReticle_t, sizeof( weapOverlayReticle_t ) );
}

static void Mark_weapOverlayReticle_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapOverlayReticle_t, count * sizeof( weapOverlayReticle_t ) );
}

static WeapOverlayInteface_t *AllocSave_WeapOverlayInteface_t()
{
	return reinterpret_cast< WeapOverlayInteface_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_WeapOverlayInteface_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeapOverlayInteface_t, sizeof( WeapOverlayInteface_t ) );
}

static void Mark_WeapOverlayInteface_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varWeapOverlayInteface_t, count * sizeof( WeapOverlayInteface_t ) );
}

static weapProjExposion_t *AllocSave_weapProjExposion_t()
{
	return reinterpret_cast< weapProjExposion_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_weapProjExposion_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varweapProjExposion_t, sizeof( weapProjExposion_t ) );
}

static void Mark_weapProjExposion_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varweapProjExposion_t, count * sizeof( weapProjExposion_t ) );
}

static WeapStickinessType *AllocSave_WeapStickinessType()
{
	return reinterpret_cast< WeapStickinessType * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_WeapStickinessType( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWeapStickinessType, sizeof( WeapStickinessType ) );
}

static void Mark_WeapStickinessTypeArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varWeapStickinessType, count * sizeof( WeapStickinessType ) );
}

static guidedMissileType_t *AllocSave_guidedMissileType_t()
{
	return reinterpret_cast< guidedMissileType_t * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_guidedMissileType_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varguidedMissileType_t, sizeof( guidedMissileType_t ) );
}

static void Mark_guidedMissileType_tArray( bool atStreamStart, int count )
{
	Mark_Stream( atStreamStart, varguidedMissileType_t, count * sizeof( guidedMissileType_t ) );
}

static flameTable *AllocSave_flameTable()
{
	return reinterpret_cast< flameTable * >( DB_AllocStreamPos( 3 ) );
}

static WeaponDef *AllocSave_WeaponDef()
{
	return reinterpret_cast< WeaponDef * >( DB_AllocStreamPos( 3 ) );
}

static WeaponDef * *AllocSave_WeaponDefPtr()
{
	return reinterpret_cast< WeaponDef * * >( DB_AllocStreamPos( 3 ) );
}

#endif
