/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef BG_WEAPONS_H
#define BG_WEAPONS_H

#include "../universal/q_shared.h"

struct XModel;
struct FxEffectDef;
struct Material;
struct snd_alias_list_t;

enum weapType_t
{
	WEAPTYPE_BULLET = 0,
	WEAPTYPE_GRENADE = 1,
	WEAPTYPE_PROJECTILE = 2,
	WEAPTYPE_BINOCULARS = 3,
	WEAPTYPE_GAS = 4,
	WEAPTYPE_BOMB = 5,
	WEAPTYPE_MINE = 6,
	WEAPTYPE_NUM = 7
};

enum weapClass_t
{
	WEAPCLASS_RIFLE = 0,
	WEAPCLASS_MG = 1,
	WEAPCLASS_SMG = 2,
	WEAPCLASS_SPREAD = 3,
	WEAPCLASS_PISTOL = 4,
	WEAPCLASS_GRENADE = 5,
	WEAPCLASS_ROCKETLAUNCHER = 6,
	WEAPCLASS_TURRET = 7,
	WEAPCLASS_NON_PLAYER = 8,
	WEAPCLASS_GAS = 9,
	WEAPCLASS_ITEM = 10,
	WEAPCLASS_NUM = 11
};

enum PenetrateType
{
	PENETRATE_TYPE_NONE = 0,
	PENETRATE_TYPE_SMALL = 1,
	PENETRATE_TYPE_MEDIUM = 2,
	PENETRATE_TYPE_LARGE = 3,
	PENETRATE_TYPE_COUNT = 4
};

enum ImpactType
{
	IMPACT_TYPE_NONE = 0,
	IMPACT_TYPE_BULLET_SMALL = 1,
	IMPACT_TYPE_BULLET_LARGE = 2,
	IMPACT_TYPE_BULLET_AP = 3,
	IMPACT_TYPE_SHOTGUN = 4,
	IMPACT_TYPE_GRENADE_BOUNCE = 5,
	IMPACT_TYPE_GRENADE_EXPLODE = 6,
	IMPACT_TYPE_RIFLE_GRENADE = 7,
	IMPACT_TYPE_ROCKET_EXPLODE = 8,
	IMPACT_TYPE_PROJECTILE_DUD = 9,
	IMPACT_TYPE_MORTAR_SHELL = 10,
	IMPACT_TYPE_TANK_SHELL = 11,
	IMPACT_TYPE_COUNT = 12
};

enum weapInventoryType_t
{
	WEAPINVENTORY_PRIMARY = 0,
	WEAPINVENTORY_OFFHAND = 1,
	WEAPINVENTORY_ITEM = 2,
	WEAPINVENTORY_ALTMODE = 3,
	WEAPINVENTORYCOUNT = 4
};

enum weapFireType_t
{
	WEAPON_FIRETYPE_FULLAUTO = 0,
	WEAPON_FIRETYPE_SINGLESHOT = 1,
	WEAPON_FIRETYPE_BURSTFIRE2 = 2,
	WEAPON_FIRETYPE_BURSTFIRE3 = 3,
	WEAPON_FIRETYPE_BURSTFIRE4 = 4,
	WEAPON_FIRETYPECOUNT = 5
};

enum weapClipType_t
{
	WEAPON_CLIPTYPE_BOTTOM = 0,
	WEAPON_CLIPTYPE_TOP = 1,
	WEAPON_CLIPTYPE_LEFT = 2,
	WEAPON_CLIPTYPE_DP28 = 3,
	WEAPON_CLIPTYPE_PTRS = 4,
	WEAPON_CLIPTYPE_LMG = 5,
	WEAPON_CLIPTYPECOUNT = 6
};

enum OffhandClass
{
	OFFHAND_CLASS_NONE = 0,
	OFFHAND_CLASS_FRAG_GRENADE = 1,
	OFFHAND_CLASS_SMOKE_GRENADE = 2,
	OFFHAND_CLASS_FLASH_GRENADE = 3,
	OFFHAND_CLASS_COUNT = 4
};

enum weapStance_t
{
	WEAPSTANCE_STAND = 0,
	WEAPSTANCE_DUCK = 1,
	WEAPSTANCE_PRONE = 2,
	WEAPSTANCE_NUM = 3
};

enum activeReticleType_t
{
	VEH_ACTIVE_RETICLE_NONE = 0,
	VEH_ACTIVE_RETICLE_PIP_ON_A_STICK = 1,
	VEH_ACTIVE_RETICLE_BOUNCING_DIAMOND = 2,
	VEH_ACTIVE_RETICLE_COUNT = 3
};

enum weaponIconRatioType_t
{
	WEAPON_ICON_RATIO_1TO1 = 0,
	WEAPON_ICON_RATIO_2TO1 = 1,
	WEAPON_ICON_RATIO_4TO1 = 2,
	WEAPON_ICON_RATIO_COUNT = 3
};

enum ammoCounterClipType_t
{
	AMMO_COUNTER_CLIP_NONE = 0,
	AMMO_COUNTER_CLIP_MAGAZINE = 1,
	AMMO_COUNTER_CLIP_SHORTMAGAZINE = 2,
	AMMO_COUNTER_CLIP_SHOTGUN = 3,
	AMMO_COUNTER_CLIP_ROCKET = 4,
	AMMO_COUNTER_CLIP_BELTFED = 5,
	AMMO_COUNTER_CLIP_ALTWEAPON = 6,
	AMMO_COUNTER_CLIP_COUNT = 7
};

enum weapOverlayReticle_t
{
	WEAPOVERLAYRETICLE_NONE = 0,
	WEAPOVERLAYRETICLE_CROSSHAIR = 1,
	WEAPOVERLAYRETICLE_NUM = 2
};

enum WeapOverlayInteface_t
{
	WEAPOVERLAYINTERFACE_NONE = 0,
	WEAPOVERLAYINTERFACE_JAVELIN = 1,
	WEAPOVERLAYINTERFACE_TURRETSCOPE = 2,
	WEAPOVERLAYINTERFACECOUNT = 3
};

enum weapProjExposion_t
{
	WEAPPROJEXP_GRENADE = 0,
	WEAPPROJEXP_ROCKET = 1,
	WEAPPROJEXP_FLASHBANG = 2,
	WEAPPROJEXP_NONE = 3,
	WEAPPROJEXP_DUD = 4,
	WEAPPROJEXP_SMOKE = 5,
	WEAPPROJEXP_HEAVY = 6,
	WEAPPROJEXP_FIRE = 7,
	WEAPPROJEXP_NAPALMBLOB = 8,
	WEAPPROJEXP_NUM = 9
};

enum WeapStickinessType
{
	WEAPSTICKINESS_NONE = 0,
	WEAPSTICKINESS_ALL = 1,
	WEAPSTICKINESS_GROUND = 2,
	WEAPSTICKINESS_GROUND_WITH_YAW = 3,
	WEAPSTICKINESS_COUNT = 4
};

enum guidedMissileType_t
{
	MISSILE_GUIDANCE_NONE = 0,
	MISSILE_GUIDANCE_SIDEWINDER = 1,
	MISSILE_GUIDANCE_HELLFIRE = 2,
	MISSILE_GUIDANCE_JAVELIN = 3,
	MISSILE_GUIDANCE_BALLISTIC = 4,
	MISSILE_GUIDANCE_COUNT = 5
};

struct SurfaceTypeSoundList
{
	char *surfaceSoundBase;
	snd_alias_list_t **soundAliasList;
};

struct flameTable
{
	float flameParam0;
	float flameParam1;
	float flameParam2;
	float flameParam3;
	float flameParam4;
	float flameParam5;
	float flameParam6;
	float flameParam7;
	float flameParam8;
	float flameParam9;
	float flameParam10;
	float flameParam11;
	float flameParam12;
	float flameParam13;
	float flameParam14;
	float flameParam15;
	float flameParam16;
	float flameParam17;
	float flameParam18;
	float flameParam19;
	float flameParam20;
	float flameParam21;
	float flameParam22;
	float flameParam23;
	float flameParam24;
	float flameParam25;
	float flameParam26;
	float flameParam27;
	float flameParam28;
	float flameParam29;
	float flameParam30;
	float flameParam31;
	float flameParam32;
	float flameParam33;
	float flameParam34;
	float flameParam35;
	float flameParam36;
	float flameParam37;
	float flameParam38;
	float flameParam39;
	float flameParam40;
	float flameParam41;
	float flameParam42;
	float flameParam43;
	float flameParam44;
	float flameParam45;
	float flameParam46;
	float flameParam47;
	float flameParam48;
	float flameParam49;
	float flameParam50;
	float flameParam51;
	float flameParam52;
	float flameParam53;
	float flameParam54;
	float flameParam55;
	float flameParam56;
	float flameParam57;
	float flameParam58;
	float flameParam59;
	float flameParam60;
	float flameParam61;
	float flameParam62;
	float flameParam63;
	float flameParam64;
	float flameParam65;
	float flameParam66;
	float flameParam67;
	float flameParam68;
	float flameParam69;
	float flameParam70;
	float flameParam71;
	float flameParam72;
	float flameParam73;
	float flameParam74;
	float flameParam75;
	float flameParam76;
	float flameParam77;
	float flameParam78;
	float flameParam79;
	float flameParam80;
	float flameParam81;
	float flameParam82;
	float flameParam83;
	float flameParam84;
	float flameParam85;
	float flameParam86;
	float flameParam87;
	float flameParam88;
	float flameParam89;
	float flameParam90;
	float flameParam91;
	float flameParam92;
	float flameParam93;
	float flameParam94;
	float flameParam95;
	float flameParam96;
	float flameParam97;
	float flameParam98;
	float flameParam99;
	float flameParam100;
	float flameParam101;
	float flameParam102;
	float flameParam103;
	float flameParam104;
	float flameParam105;
	const char *name;
	Material *flameMaterial0;
	Material *flameMaterial1;
	Material *flameMaterial2;
	Material *flameMaterial3;
	Material *flameMaterial4;
	Material *flameMaterial5;
	Material *flameMaterial6;
	Material *flameMaterial7;
	snd_alias_list_t *flameSound0;
	snd_alias_list_t *flameSound1;
	snd_alias_list_t *flameSound2;
	snd_alias_list_t *flameSound3;
};

struct WeaponDef
{
	const char *szInternalName;
	const char *szDisplayName;
	const char *szOverlayName;
	XModel *gunXModel[16];
	XModel *handXModel;
	const char *szXAnims[35];
	const char *szModeName;
	unsigned short hideTags[8];
	unsigned short notetrackSoundMapKeys[20];
	unsigned short notetrackSoundMapValues[20];
	int playerAnimType;
	weapType_t weapType;
	weapClass_t weapClass;
	PenetrateType penetrateType;
	ImpactType impactType;
	weapInventoryType_t inventoryType;
	weapFireType_t fireType;
	weapClipType_t clipType;
	int weaponField_160;
	float weaponField_164;
	float weaponField_168;
	float weaponField_16C;
	int weaponField_170;
	OffhandClass offhandClass;
	weapStance_t stance;
	FxEffectDef *weaponField_17C;
	FxEffectDef *weaponField_180;
	snd_alias_list_t *pickupSound;
	snd_alias_list_t *weaponField_188;
	snd_alias_list_t *ammoPickupSound;
	snd_alias_list_t *weaponField_190;
	snd_alias_list_t *weaponField_194;
	snd_alias_list_t *weaponField_198;
	snd_alias_list_t *weaponField_19C;
	snd_alias_list_t *weaponField_1A0;
	snd_alias_list_t *weaponField_1A4;
	snd_alias_list_t *weaponField_1A8;
	snd_alias_list_t *weaponField_1AC;
	snd_alias_list_t *weaponField_1B0;
	snd_alias_list_t *weaponField_1B4;
	snd_alias_list_t *weaponField_1B8;
	snd_alias_list_t *weaponField_1BC;
	snd_alias_list_t *emptyFireSound;
	snd_alias_list_t *weaponField_1C4;
	snd_alias_list_t *weaponField_1C8;
	snd_alias_list_t *weaponField_1CC;
	snd_alias_list_t *weaponField_1D0;
	snd_alias_list_t *weaponField_1D4;
	snd_alias_list_t *weaponField_1D8;
	snd_alias_list_t *weaponField_1DC;
	snd_alias_list_t *weaponField_1E0;
	snd_alias_list_t *weaponField_1E4;
	snd_alias_list_t *weaponField_1E8;
	snd_alias_list_t *weaponField_1EC;
	snd_alias_list_t *weaponField_1F0;
	snd_alias_list_t *weaponField_1F4;
	snd_alias_list_t *weaponField_1F8;
	snd_alias_list_t *weaponField_1FC;
	snd_alias_list_t *weaponField_200;
	snd_alias_list_t *weaponField_204;
	snd_alias_list_t *weaponField_208;
	snd_alias_list_t *weaponField_20C;
	snd_alias_list_t *weaponField_210;
	snd_alias_list_t *weaponField_214;
	snd_alias_list_t *weaponField_218;
	snd_alias_list_t *weaponField_21C;
	snd_alias_list_t *weaponField_220;
	snd_alias_list_t *weaponField_224;
	snd_alias_list_t *weaponField_228;
	snd_alias_list_t *weaponField_22C;
	snd_alias_list_t *weaponField_230;
	snd_alias_list_t *weaponField_234;
	snd_alias_list_t *weaponField_238;
	snd_alias_list_t *weaponField_23C;
	snd_alias_list_t *weaponField_240;
	snd_alias_list_t *weaponField_244;
	snd_alias_list_t *weaponField_248;
	snd_alias_list_t *weaponField_24C;
	snd_alias_list_t *raiseSound;
	snd_alias_list_t *weaponField_254;
	snd_alias_list_t *weaponField_258;
	snd_alias_list_t *weaponField_25C;
	snd_alias_list_t *putawaySound;
	snd_alias_list_t *weaponField_264;
	snd_alias_list_t *weaponField_268;
	snd_alias_list_t *weaponField_26C;
	snd_alias_list_t **bounceSound;
	const char *weaponField_274;
	const char *weaponField_278;
	const char *weaponField_27C;
	int weaponField_280;
	int weaponField_284;
	int weaponField_288;
	FxEffectDef *viewShellEjectEffect;
	FxEffectDef *worldShellEjectEffect;
	FxEffectDef *viewLastShotEjectEffect;
	FxEffectDef *worldLastShotEjectEffect;
	Material *weaponField_29C;
	Material *weaponField_2A0;
	int weaponField_2A4;
	int weaponField_2A8;
	int weaponField_2AC;
	activeReticleType_t activeReticleType;
	float weaponField_2B4[3];
	float weaponField_2C0[3];
	float weaponField_2CC[3];
	float weaponField_2D8[3];
	float weaponField_2E4[3];
	float weaponField_2F0[3];
	float weaponField_2FC[2];
	float weaponField_304;
	float weaponField_308[3];
	float weaponField_314[3];
	float weaponField_320[2];
	float weaponField_328;
	float weaponField_32C[3];
	float weaponField_338[3];
	float weaponField_344[3];
	float weaponField_350[3];
	float weaponField_35C;
	float weaponField_360;
	float weaponField_364;
	float weaponField_368;
	float weaponField_36C;
	float weaponField_370;
	float weaponField_374;
	float weaponField_378;
	float weaponField_37C;
	float weaponField_380;
	XModel *weaponField_384[16];
	XModel *weaponField_3C4;
	XModel *weaponField_3C8;
	XModel *weaponField_3CC;
	XModel *weaponField_3D0;
	XModel *weaponField_3D4;
	Material *weaponField_3D8;
	weaponIconRatioType_t hudIconRatio;
	Material *weaponField_3E0;
	weaponIconRatioType_t ammoCounterIconRatio;
	ammoCounterClipType_t ammoCounterClip;
	int weaponField_3EC;
	const char *szAmmoName;
	int weaponField_3F4;
	const char *szClipName;
	int weaponField_3FC;
	int iAmmoIndex;
	int weaponField_404;
	int weaponField_408;
	int weaponField_40C;
	const char *weaponField_410;
	int weaponField_414;
	int weaponField_418;
	int weaponField_41C;
	int weaponField_420;
	float weaponField_424;
	float weaponField_428;
	int weaponField_42C;
	int weaponField_430;
	int weaponField_434;
	int weaponField_438;
	int weaponField_43C;
	int weaponField_440;
	int weaponField_444;
	int weaponField_448;
	int weaponField_44C;
	int weaponField_450;
	int weaponField_454;
	int weaponField_458;
	int weaponField_45C;
	int weaponField_460;
	int weaponField_464;
	int weaponField_468;
	int weaponField_46C;
	int weaponField_470;
	int weaponField_474;
	int weaponField_478;
	int weaponField_47C;
	int weaponField_480;
	int weaponField_484;
	int weaponField_488;
	int weaponField_48C;
	int weaponField_490;
	int weaponField_494;
	int weaponField_498;
	int weaponField_49C;
	int weaponField_4A0;
	int weaponField_4A4;
	int weaponField_4A8;
	int weaponField_4AC;
	int weaponField_4B0;
	int weaponField_4B4;
	int weaponField_4B8;
	int weaponField_4BC;
	int weaponField_4C0;
	int weaponField_4C4;
	int weaponField_4C8;
	int weaponField_4CC;
	int weaponField_4D0;
	int weaponField_4D4;
	int weaponField_4D8;
	int weaponField_4DC;
	int weaponField_4E0;
	int weaponField_4E4;
	float weaponField_4E8;
	float weaponField_4EC;
	float weaponField_4F0;
	int weaponField_4F4;
	float weaponField_4F8;
	float enemyCrosshairRange;
	int weaponField_500;
	float weaponField_504;
	float weaponField_508;
	float sprintDurationScale;
	float weaponField_510;
	float weaponField_514;
	float weaponField_518;
	Material *weaponField_51C;
	Material *weaponField_520;
	weapOverlayReticle_t overlayReticle;
	WeapOverlayInteface_t overlayInterface;
	float weaponField_52C;
	float weaponField_530;
	float weaponField_534;
	float weaponField_538;
	float weaponField_53C;
	float weaponField_540;
	float weaponField_544;
	float weaponField_548;
	float weaponField_54C;
	float weaponField_550;
	float weaponField_554;
	float weaponField_558;
	float weaponField_55C;
	float weaponField_560;
	float weaponField_564;
	float weaponField_568;
	float weaponField_56C;
	int iAdsTransInTime;
	int iAdsTransOutTime;
	float weaponField_578;
	float weaponField_57C;
	float weaponField_580;
	float weaponField_584;
	float weaponField_588;
	float weaponField_58C;
	float weaponField_590;
	float weaponField_594;
	float weaponField_598;
	float weaponField_59C;
	float weaponField_5A0;
	float weaponField_5A4;
	float weaponField_5A8;
	float weaponField_5AC;
	float weaponField_5B0;
	float weaponField_5B4;
	float weaponField_5B8;
	float weaponField_5BC;
	float weaponField_5C0;
	float weaponField_5C4;
	float weaponField_5C8;
	int weaponField_5CC;
	int weaponField_5D0;
	int weaponField_5D4;
	int weaponField_5D8;
	int weaponField_5DC;
	float weaponField_5E0;
	float weaponField_5E4;
	int weaponField_5E8;
	int weaponField_5EC;
	int iClipIndex;
	int iDropHintStringIndex;
	int weaponField_5F8;
	int weaponField_5FC;
	int weaponField_600;
	int weaponField_604;
	int weaponField_608;
	int weaponField_60C;
	Material *weaponField_610;
	weaponIconRatioType_t killIconRatio;
	int weaponField_618;
	Material *weaponField_61C;
	weaponIconRatioType_t dpadIconRatio;
	int weaponField_624;
	int weaponField_628;
	int iKillIconIndex;
	int weaponField_630;
	int weaponField_634;
	const char *weaponField_638;
	unsigned int weaponField_63C;
	int weaponField_640;
	int weaponField_644;
	int weaponField_648;
	int weaponField_64C;
	int weaponField_650;
	int weaponField_654;
	int weaponField_658;
	int weaponField_65C;
	float weaponField_660;
	int iProjectileSpeed;
	int weaponField_668;
	int weaponField_66C;
	int weaponField_670;
	float weaponField_674;
	float weaponField_678;
	float weaponField_67C;
	XModel *weaponField_680;
	weapProjExposion_t projExplosion;
	FxEffectDef *weaponField_688;
	int weaponField_68C;
	FxEffectDef *weaponField_690;
	snd_alias_list_t *weaponField_694;
	snd_alias_list_t *weaponField_698;
	snd_alias_list_t *weaponField_69C;
	snd_alias_list_t *weaponField_6A0;
	int weaponField_6A4;
	WeapStickinessType stickiness;
	int weaponField_6AC;
	int weaponField_6B0;
	int weaponField_6B4;
	int weaponField_6B8;
	int weaponField_6BC;
	float weaponField_6C0;
	float weaponField_6C4[31];
	float weaponField_740[31];
	FxEffectDef *weaponField_7BC;
	float weaponField_7C0[3];
	guidedMissileType_t guidedMissileType;
	float weaponField_7D0;
	int weaponField_7D4;
	FxEffectDef *weaponField_7D8;
	snd_alias_list_t *weaponField_7DC;
	float weaponField_7E0;
	float weaponField_7E4;
	float weaponField_7E8;
	int weaponField_7EC;
	float weaponField_7F0;
	float weaponField_7F4;
	float weaponField_7F8;
	float weaponField_7FC;
	float weaponField_800;
	float weaponField_804;
	float weaponField_808;
	float weaponField_80C;
	float weaponField_810;
	float weaponField_814;
	float weaponField_818;
	float weaponField_81C;
	float weaponField_820;
	float weaponField_824;
	float weaponField_828;
	float weaponField_82C;
	float weaponField_830;
	int weaponField_834;
	float weaponField_838;
	float weaponField_83C;
	float weaponField_840;
	float weaponField_844;
	float weaponField_848;
	float weaponField_84C;
	float weaponField_850;
	float weaponField_854;
	float weaponField_858;
	float weaponField_85C;
	float weaponField_860;
	float weaponField_864;
	float weaponField_868;
	float weaponField_86C;
	float weaponField_870;
	float weaponField_874;
	float weaponField_878;
	float weaponField_87C;
	const char *accuracyGraphName[2];
	vec2_t *accuracyGraphKnots[2];
	vec2_t *originalAccuracyGraphKnots[2];
	int accuracyGraphKnotCount[2];
	int originalAccuracyGraphKnotCount[2];
	int weaponField_8A8;
	float weaponField_8AC;
	float weaponField_8B0;
	float weaponField_8B4;
	float weaponField_8B8;
	float weaponField_8BC;
	float weaponField_8C0;
	float weaponField_8C4;
	float weaponField_8C8[2];
	float weaponField_8D0[2];
	float weaponField_8D8;
	float weaponField_8DC;
	float weaponField_8E0;
	float weaponField_8E4;
	float weaponField_8E8;
	float weaponField_8EC;
	const char *weaponField_8F0;
	const char *weaponField_8F4;
	int weaponField_8F8;
	int iAltWeaponIndex;
	float weaponField_900;
	float weaponField_904;
	const char *weaponField_908;
	float fOOPosAnimLength[2];
	int weaponField_914;
	int weaponField_918;
	float fMaxDamageRange;
	float fMinDamageRange;
	float destabilizationRateTime;
	float destabilizationCurvatureMax;
	int weaponField_92C;
	float weaponField_930[19];
	const char *fireRumble;
	const char *meleeImpactRumble;
	float weaponField_984;
	float weaponField_988;
	float weaponField_98C;
	float weaponField_990;
	const char *flameTableFirstPerson;
	const char *flameTableThirdPerson;
	flameTable *flameTableFirstPersonPtr;
	flameTable *flameTableThirdPersonPtr;
	FxEffectDef *weaponField_9A4;
	FxEffectDef *weaponField_9A8;
};

void BG_LoadPlayerAnimTypes( void );
WeaponDef *BG_LoadWeaponDefInternal( const char *folder, const char *name );
WeaponDef *BG_LoadDefaultWeaponDef_LoadObj( void );
bool G_ParseWeaponAccurayGraphs( WeaponDef *weaponDef );

#endif
