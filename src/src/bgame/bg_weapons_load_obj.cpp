/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/com_memory.h"
#include "../universal/q_parse.h"
#include "../universal/surfaceflags.h"
#include "../universal/file_system.h"
#include "bg_weapons.h"
#include "bg_weapon_states.h"

extern const char *Com_LoadRawTextFile( const char *fullpath );
extern void Com_UnloadRawTextFile( const char *filebuf );
extern int Info_Validate( const char *s );
extern char *I_strlwr( char *s );
extern snd_alias_list_t *Com_FindSoundAlias( const char *name );
extern void SetConfigString( char **ppszDest, const char *pszSrc );
extern int ParseConfigStringToStructCustomSize( unsigned char *pStruct, const cspField_t *pFieldList, const int iNumFields, const char *pszBuffer, const int iMaxFieldTypes, int ( *parseSpecialFieldType )( unsigned char *, const char *, const int, const int ), void ( *parseStrcpy )( unsigned char *, const char * ) );
extern "C" unsigned int SL_GetStringOfSize( const char *str, unsigned int user, unsigned int len, int type );
extern unsigned int SL_GetLowercaseString( const char *str, unsigned int user );
extern "C" unsigned int SL_ConvertToLowercase( unsigned int stringValue, unsigned int user, int type );

enum weapFieldType_t
{
	WFT_WEAPONTYPE = 12,
	WFT_WEAPONCLASS = 13,
	WFT_OVERLAYRETICLE = 14,
	WFT_PENETRATE_TYPE = 15,
	WFT_IMPACT_TYPE = 16,
	WFT_STANCE = 17,
	WFT_PROJ_EXPLOSION = 18,
	WFT_OFFHAND_CLASS = 19,
	WFT_ANIMTYPE = 20,
	WFT_ACTIVE_RETICLE_TYPE = 21,
	WFT_GUIDED_MISSILE_TYPE = 22,
	WFT_BOUNCE_SOUND = 23,
	WFT_STICKINESS = 24,
	WFT_OVERLAYINTERFACE = 25,
	WFT_INVENTORYTYPE = 26,
	WFT_FIRETYPE = 27,
	WFT_CLIPTYPE = 28,
	WFT_AMMOCOUNTER_CLIPTYPE = 29,
	WFT_ICONRATIO_HUD = 30,
	WFT_ICONRATIO_AMMOCOUNTER = 31,
	WFT_ICONRATIO_KILL = 32,
	WFT_ICONRATIO_DPAD = 33,
	WFT_HIDETAGS = 34,
	WFT_NOTETRACKSOUNDMAP = 35,
	WFT_NUM_FIELD_TYPES = 36
};

#define MAX_PLAYER_ANIM_TYPES 64
#define MAX_SURFACE_TYPE_SOUND_LISTS 16
#define MAX_FLAME_TABLES 8

static const char *szWeapTypeNames[WEAPTYPE_NUM] =
{
	"bullet",
	"grenade",
	"projectile",
	"binoculars",
	"gas",
	"bomb",
	"mine"
};

static const char *szWeapClassNames[WEAPCLASS_NUM] =
{
	"rifle",
	"mg",
	"smg",
	"spread",
	"pistol",
	"grenade",
	"rocketlauncher",
	"turret",
	"non-player",
	"gas",
	"item"
};

static const char *szWeapInventoryTypeNames[WEAPINVENTORYCOUNT] =
{
	"primary",
	"offhand",
	"item",
	"altmode"
};

static const char *szWeapFireTypeNames[WEAPON_FIRETYPECOUNT] =
{
	"Full Auto",
	"Single Shot",
	"2-Round Burst",
	"3-Round Burst",
	"4-Round Burst"
};

static const char *szWeapClipTypeNames[WEAPON_CLIPTYPECOUNT] =
{
	"bottom",
	"top",
	"left",
	"dp28",
	"ptrs",
	"lmg"
};

static const char *penetrateTypeNames[PENETRATE_TYPE_COUNT] =
{
	"none",
	"small",
	"medium",
	"large"
};

static const char *impactTypeNames[IMPACT_TYPE_COUNT] =
{
	"none",
	"bullet_small",
	"bullet_large",
	"bullet_ap",
	"shotgun",
	"grenade_bounce",
	"grenade_explode",
	"rifle_grenade",
	"rocket_explode",
	"projectile_dud",
	"mortar_shell",
	"tank_shell"
};

static const char *szProjectileExplosionNames[WEAPPROJEXP_NUM] =
{
	"grenade",
	"rocket",
	"flashbang",
	"none",
	"dud",
	"smoke",
	"heavy explosive",
	"fire",
	"napalmblob"
};

static const char *szWeapOverlayReticleNames[WEAPOVERLAYRETICLE_NUM] =
{
	"none",
	"crosshair"
};

static const char *szWeapStanceNames[WEAPSTANCE_NUM] =
{
	"stand",
	"duck",
	"prone"
};

static const char *offhandClassNames[OFFHAND_CLASS_COUNT] =
{
	"None",
	"Frag Grenade",
	"Smoke Grenade",
	"Flash Grenade"
};

static const char *activeReticleNames[VEH_ACTIVE_RETICLE_COUNT] =
{
	"None",
	"Pip-On-A-Stick",
	"Bouncing diamond"
};

static const char *guidedMissileNames[MISSILE_GUIDANCE_COUNT] =
{
	"None",
	"Sidewinder",
	"Hellfire",
	"Javelin",
	"Ballistic"
};

static const char *stickinessNames[WEAPSTICKINESS_COUNT] =
{
	"Don't stick",
	"Stick to all",
	"Stick to ground",
	"Stick to ground, maintain yaw"
};

static const char *overlayInterfaceNames[WEAPOVERLAYINTERFACECOUNT] =
{
	"None",
	"Javelin",
	"Turret Scope"
};

static const char *ammoCounterClipNames[AMMO_COUNTER_CLIP_COUNT] =
{
	"None",
	"Magazine",
	"ShortMagazine",
	"Shotgun",
	"Rocket",
	"Beltfed",
	"AltWeapon"
};

static const char *weapIconRatioNames[WEAPON_ICON_RATIO_COUNT] =
{
	"1:1",
	"2:1",
	"4:1"
};

static cspField_t weaponDefFields[] =
{
	{ "displayName", 4, 0 },
	{ "AIOverlayDescription", 8, 0 },
	{ "modeName", 220, 0 },
	{ "playerAnimType", 320, 20 },
	{ "gunModel", 12, 9 },
	{ "gunModel2", 16, 9 },
	{ "gunModel3", 20, 9 },
	{ "gunModel4", 24, 9 },
	{ "gunModel5", 28, 9 },
	{ "gunModel6", 32, 9 },
	{ "gunModel7", 36, 9 },
	{ "gunModel8", 40, 9 },
	{ "gunModel9", 44, 9 },
	{ "gunModel10", 48, 9 },
	{ "gunModel11", 52, 9 },
	{ "gunModel12", 56, 9 },
	{ "gunModel13", 60, 9 },
	{ "gunModel14", 64, 9 },
	{ "gunModel15", 68, 9 },
	{ "gunModel16", 72, 9 },
	{ "handModel", 76, 9 },
	{ "hideTags", 224, 34 },
	{ "notetrackSoundMap", 240, 35 },
	{ "idleAnim", 84, 0 },
	{ "emptyIdleAnim", 88, 0 },
	{ "fireAnim", 92, 0 },
	{ "holdFireAnim", 96, 0 },
	{ "lastShotAnim", 100, 0 },
	{ "detonateAnim", 188, 0 },
	{ "rechamberAnim", 104, 0 },
	{ "meleeAnim", 108, 0 },
	{ "meleeChargeAnim", 112, 0 },
	{ "reloadAnim", 116, 0 },
	{ "reloadEmptyAnim", 120, 0 },
	{ "reloadStartAnim", 124, 0 },
	{ "reloadEndAnim", 128, 0 },
	{ "raiseAnim", 132, 0 },
	{ "dropAnim", 140, 0 },
	{ "firstRaiseAnim", 136, 0 },
	{ "altRaiseAnim", 144, 0 },
	{ "altDropAnim", 148, 0 },
	{ "quickRaiseAnim", 152, 0 },
	{ "quickDropAnim", 156, 0 },
	{ "emptyRaiseAnim", 160, 0 },
	{ "emptyDropAnim", 164, 0 },
	{ "sprintInAnim", 168, 0 },
	{ "sprintLoopAnim", 172, 0 },
	{ "sprintOutAnim", 176, 0 },
	{ "deployAnim", 180, 0 },
	{ "breakdownAnim", 184, 0 },
	{ "nightVisionWearAnim", 192, 0 },
	{ "nightVisionRemoveAnim", 196, 0 },
	{ "adsFireAnim", 200, 0 },
	{ "adsLastShotAnim", 204, 0 },
	{ "adsRechamberAnim", 208, 0 },
	{ "adsUpAnim", 212, 0 },
	{ "adsDownAnim", 216, 0 },
	{ "deployAnim", 180, 0 },
	{ "breakdownAnim", 184, 0 },
	{ "script", 2312, 0 },
	{ "weaponType", 324, 12 },
	{ "weaponClass", 328, 13 },
	{ "penetrateType", 332, 15 },
	{ "impactType", 336, 16 },
	{ "inventoryType", 340, 26 },
	{ "fireType", 344, 27 },
	{ "clipType", 348, 28 },
	{ "offhandClass", 372, 19 },
	{ "viewFlashEffect", 380, 8 },
	{ "worldFlashEffect", 384, 8 },
	{ "pickupSound", 388, 11 },
	{ "pickupSoundPlayer", 392, 11 },
	{ "ammoPickupSound", 396, 11 },
	{ "ammoPickupSoundPlayer", 400, 11 },
	{ "projectileSound", 404, 11 },
	{ "pullbackSound", 408, 11 },
	{ "pullbackSoundPlayer", 412, 11 },
	{ "fireSound", 416, 11 },
	{ "crackSound", 456, 11 },
	{ "whizbySound", 456, 11 },
	{ "fireSoundPlayer", 420, 11 },
	{ "loopFireSound", 424, 11 },
	{ "loopFireSoundPlayer", 428, 11 },
	{ "stopFireSound", 432, 11 },
	{ "stopFireSoundPlayer", 436, 11 },
	{ "lastShotSound", 440, 11 },
	{ "lastShotSoundPlayer", 444, 11 },
	{ "emptyFireSound", 448, 11 },
	{ "emptyFireSoundPlayer", 452, 11 },
	{ "meleeSwipeSound", 464, 11 },
	{ "meleeSwipeSoundPlayer", 468, 11 },
	{ "meleeHitSound", 472, 11 },
	{ "meleeMissSound", 476, 11 },
	{ "rechamberSound", 480, 11 },
	{ "rechamberSoundPlayer", 484, 11 },
	{ "reloadSound", 488, 11 },
	{ "reloadSoundPlayer", 492, 11 },
	{ "reloadEmptySound", 496, 11 },
	{ "reloadEmptySoundPlayer", 500, 11 },
	{ "reloadStartSound", 504, 11 },
	{ "reloadStartSoundPlayer", 508, 11 },
	{ "reloadEndSound", 512, 11 },
	{ "reloadEndSoundPlayer", 516, 11 },
	{ "rotateLoopSound", 520, 11 },
	{ "rotateLoopSoundPlayer", 524, 11 },
	{ "deploySound", 528, 11 },
	{ "deploySoundPlayer", 532, 11 },
	{ "finishDeploySound", 536, 11 },
	{ "finishDeploySoundPlayer", 540, 11 },
	{ "breakdownSound", 544, 11 },
	{ "breakdownSoundPlayer", 548, 11 },
	{ "finishBreakdownSound", 552, 11 },
	{ "finishBreakdownSoundPlayer", 556, 11 },
	{ "detonateSound", 560, 11 },
	{ "detonateSoundPlayer", 564, 11 },
	{ "nightVisionWearSound", 568, 11 },
	{ "nightVisionWearSoundPlayer", 572, 11 },
	{ "nightVisionRemoveSound", 576, 11 },
	{ "nightVisionRemoveSoundPlayer", 580, 11 },
	{ "raiseSound", 592, 11 },
	{ "raiseSoundPlayer", 596, 11 },
	{ "firstRaiseSound", 600, 11 },
	{ "firstRaiseSoundPlayer", 604, 11 },
	{ "altSwitchSound", 584, 11 },
	{ "altSwitchSoundPlayer", 588, 11 },
	{ "putawaySound", 608, 11 },
	{ "putawaySoundPlayer", 612, 11 },
	{ "overheatSound", 616, 11 },
	{ "overheatSoundPlayer", 620, 11 },
	{ "bounceSound", 624, 23 },
	{ "standMountedWeapdef", 628, 0 },
	{ "crouchMountedWeapdef", 632, 0 },
	{ "proneMountedWeapdef", 636, 0 },
	{ "viewShellEjectEffect", 652, 8 },
	{ "worldShellEjectEffect", 656, 8 },
	{ "viewLastShotEjectEffect", 660, 8 },
	{ "worldLastShotEjectEffect", 664, 8 },
	{ "reticleCenter", 668, 10 },
	{ "reticleSide", 672, 10 },
	{ "reticleCenterSize", 676, 4 },
	{ "reticleSideSize", 680, 4 },
	{ "reticleMinOfs", 684, 4 },
	{ "activeReticleType", 688, 21 },
	{ "standMoveF", 692, 6 },
	{ "standMoveR", 696, 6 },
	{ "standMoveU", 700, 6 },
	{ "standRotP", 704, 6 },
	{ "standRotY", 708, 6 },
	{ "standRotR", 712, 6 },
	{ "duckedOfsF", 716, 6 },
	{ "duckedOfsR", 720, 6 },
	{ "duckedOfsU", 724, 6 },
	{ "duckedMoveF", 728, 6 },
	{ "duckedMoveR", 732, 6 },
	{ "duckedMoveU", 736, 6 },
	{ "duckedSprintOfsF", 740, 6 },
	{ "duckedSprintOfsR", 744, 6 },
	{ "duckedSprintOfsU", 748, 6 },
	{ "duckedSprintRotP", 752, 6 },
	{ "duckedSprintRotY", 756, 6 },
	{ "duckedSprintRotR", 760, 6 },
	{ "duckedSprintBobH", 764, 6 },
	{ "duckedSprintBobV", 768, 6 },
	{ "duckedSprintScale", 772, 6 },
	{ "sprintOfsF", 776, 6 },
	{ "sprintOfsR", 780, 6 },
	{ "sprintOfsU", 784, 6 },
	{ "sprintRotP", 788, 6 },
	{ "sprintRotY", 792, 6 },
	{ "sprintRotR", 796, 6 },
	{ "sprintBobH", 800, 6 },
	{ "sprintBobV", 804, 6 },
	{ "sprintScale", 808, 6 },
	{ "duckedRotP", 812, 6 },
	{ "duckedRotY", 816, 6 },
	{ "duckedRotR", 820, 6 },
	{ "proneOfsF", 824, 6 },
	{ "proneOfsR", 828, 6 },
	{ "proneOfsU", 832, 6 },
	{ "proneMoveF", 836, 6 },
	{ "proneMoveR", 840, 6 },
	{ "proneMoveU", 844, 6 },
	{ "proneRotP", 848, 6 },
	{ "proneRotY", 852, 6 },
	{ "proneRotR", 856, 6 },
	{ "posMoveRate", 860, 6 },
	{ "posProneMoveRate", 864, 6 },
	{ "standMoveMinSpeed", 868, 6 },
	{ "duckedMoveMinSpeed", 872, 6 },
	{ "proneMoveMinSpeed", 876, 6 },
	{ "posRotRate", 880, 6 },
	{ "posProneRotRate", 884, 6 },
	{ "standRotMinSpeed", 888, 6 },
	{ "duckedRotMinSpeed", 892, 6 },
	{ "proneRotMinSpeed", 896, 6 },
	{ "worldModel", 900, 9 },
	{ "worldModel2", 904, 9 },
	{ "worldModel3", 908, 9 },
	{ "worldModel4", 912, 9 },
	{ "worldModel5", 916, 9 },
	{ "worldModel6", 920, 9 },
	{ "worldModel7", 924, 9 },
	{ "worldModel8", 928, 9 },
	{ "worldModel9", 932, 9 },
	{ "worldModel10", 936, 9 },
	{ "worldModel11", 940, 9 },
	{ "worldModel12", 944, 9 },
	{ "worldModel13", 948, 9 },
	{ "worldModel14", 952, 9 },
	{ "worldModel15", 956, 9 },
	{ "worldModel16", 960, 9 },
	{ "worldClipModel", 964, 9 },
	{ "rocketModel", 968, 9 },
	{ "knifeModel", 972, 9 },
	{ "worldKnifeModel", 976, 9 },
	{ "mountedModel", 980, 9 },
	{ "hudIcon", 984, 10 },
	{ "hudIconRatio", 988, 30 },
	{ "ammoCounterIcon", 992, 10 },
	{ "ammoCounterIconRatio", 996, 31 },
	{ "ammoCounterClip", 1000, 29 },
	{ "startAmmo", 1004, 4 },
	{ "ammoName", 1008, 0 },
	{ "clipName", 1016, 0 },
	{ "maxAmmo", 1028, 4 },
	{ "clipSize", 1032, 4 },
	{ "shotCount", 1036, 4 },
	{ "sharedAmmoCapName", 1040, 0 },
	{ "sharedAmmoCap", 1048, 4 },
	{ "unlimitedAmmo", 1052, 4 },
	{ "overheatWeapon", 352, 4 },
	{ "overheatRate", 356, 6 },
	{ "cooldownRate", 360, 6 },
	{ "overheatEndVal", 364, 6 },
	{ "coolWhileFiring", 368, 4 },
	{ "damage", 1056, 4 },
	{ "damageDuration", 1060, 6 },
	{ "damageInterval", 1064, 6 },
	{ "playerDamage", 1068, 4 },
	{ "meleeDamage", 1072, 4 },
	{ "minDamage", 2324, 4 },
	{ "minPlayerDamage", 2328, 4 },
	{ "maxDamageRange", 2332, 6 },
	{ "minDamageRange", 2336, 6 },
	{ "destabilizationRateTime", 2340, 6 },
	{ "destabilizationCurvatureMax", 2344, 6 },
	{ "destabilizeDistance", 2348, 4 },
	{ "fireDelay", 1080, 7 },
	{ "meleeDelay", 1084, 7 },
	{ "meleeChargeDelay", 1088, 7 },
	{ "fireTime", 1096, 7 },
	{ "rechamberTime", 1100, 7 },
	{ "rechamberBoltTime", 1104, 7 },
	{ "holdFireTime", 1108, 7 },
	{ "detonateTime", 1112, 7 },
	{ "detonateDelay", 1092, 7 },
	{ "meleeTime", 1116, 7 },
	{ "meleeChargeTime", 1120, 7 },
	{ "reloadTime", 1124, 7 },
	{ "reloadShowRocketTime", 1128, 7 },
	{ "reloadEmptyTime", 1132, 7 },
	{ "reloadAddTime", 1136, 7 },
	{ "reloadEmptyAddTime", 1140, 7 },
	{ "reloadStartTime", 1144, 7 },
	{ "reloadStartAddTime", 1148, 7 },
	{ "reloadEndTime", 1152, 7 },
	{ "dropTime", 1156, 7 },
	{ "raiseTime", 1160, 7 },
	{ "altDropTime", 1164, 7 },
	{ "altRaiseTime", 1168, 7 },
	{ "quickDropTime", 1172, 7 },
	{ "quickRaiseTime", 1176, 7 },
	{ "firstRaiseTime", 1180, 7 },
	{ "emptyRaiseTime", 1184, 7 },
	{ "emptyDropTime", 1188, 7 },
	{ "sprintInTime", 1192, 7 },
	{ "sprintLoopTime", 1196, 7 },
	{ "sprintOutTime", 1200, 7 },
	{ "deployTime", 1204, 7 },
	{ "breakdownTime", 1208, 7 },
	{ "nightVisionWearTime", 1212, 7 },
	{ "nightVisionWearTimeFadeOutEnd", 1216, 7 },
	{ "nightVisionWearTimePowerUp", 1220, 7 },
	{ "nightVisionRemoveTime", 1224, 7 },
	{ "nightVisionRemoveTimePowerDown", 1228, 7 },
	{ "nightVisionRemoveTimeFadeInStart", 1232, 7 },
	{ "fuseTime", 1236, 7 },
	{ "aifuseTime", 1240, 7 },
	{ "requireLockonToFire", 1244, 5 },
	{ "noAdsWhenMagEmpty", 1248, 5 },
	{ "avoidDropCleanup", 1252, 5 },
	{ "autoAimRange", 1256, 6 },
	{ "aimAssistRange", 1260, 6 },
	{ "aimAssistRangeAds", 1264, 6 },
	{ "mountableWeapon", 1268, 5 },
	{ "aimPadding", 1272, 6 },
	{ "enemyCrosshairRange", 1276, 6 },
	{ "crosshairColorChange", 1280, 5 },
	{ "moveSpeedScale", 1284, 6 },
	{ "adsMoveSpeedScale", 1288, 6 },
	{ "sprintDurationScale", 1292, 6 },
	{ "idleCrouchFactor", 1416, 6 },
	{ "idleProneFactor", 1420, 6 },
	{ "gunMaxPitch", 1424, 6 },
	{ "gunMaxYaw", 1428, 6 },
	{ "swayMaxAngle", 1432, 6 },
	{ "swayLerpSpeed", 1436, 6 },
	{ "swayPitchScale", 1440, 6 },
	{ "swayYawScale", 1444, 6 },
	{ "swayHorizScale", 1448, 6 },
	{ "swayVertScale", 1452, 6 },
	{ "swayShellShockScale", 1456, 6 },
	{ "adsSwayMaxAngle", 1460, 6 },
	{ "adsSwayLerpSpeed", 1464, 6 },
	{ "adsSwayPitchScale", 1468, 6 },
	{ "adsSwayYawScale", 1472, 6 },
	{ "adsSwayHorizScale", 1476, 6 },
	{ "adsSwayVertScale", 1480, 6 },
	{ "rifleBullet", 1484, 5 },
	{ "armorPiercing", 1488, 5 },
	{ "boltAction", 1492, 5 },
	{ "aimDownSight", 1496, 5 },
	{ "rechamberWhileAds", 1500, 5 },
	{ "adsViewErrorMin", 1504, 6 },
	{ "adsViewErrorMax", 1508, 6 },
	{ "clipOnly", 1516, 5 },
	{ "canUseInVehicle", 1520, 5 },
	{ "noDropsOrRaises", 1524, 5 },
	{ "cookOffHold", 1512, 5 },
	{ "adsFire", 1528, 5 },
	{ "cancelAutoHolsterWhenEmpty", 1532, 5 },
	{ "suppressAmmoReserveDisplay", 1536, 5 },
	{ "enhanced", 1540, 5 },
	{ "laserSightDuringNightvision", 1544, 5 },
	{ "bayonet", 1548, 5 },
	{ "killIcon", 1552, 10 },
	{ "killIconRatio", 1556, 32 },
	{ "flipKillIcon", 1560, 5 },
	{ "dpadIcon", 1564, 10 },
	{ "dpadIconRatio", 1568, 33 },
	{ "noPartialReload", 1572, 5 },
	{ "segmentedReload", 1576, 5 },
	{ "noADSAutoReload", 1580, 5 },
	{ "reloadAmmoAdd", 1584, 4 },
	{ "reloadStartAdd", 1588, 4 },
	{ "altWeapon", 1592, 0 },
	{ "dropAmmoMin", 1600, 4 },
	{ "dropAmmoMax", 1604, 4 },
	{ "blocksProne", 1608, 5 },
	{ "silenced", 1612, 5 },
	{ "explosionRadius", 1616, 4 },
	{ "explosionRadiusMin", 1620, 4 },
	{ "explosionInnerDamage", 1624, 4 },
	{ "explosionOuterDamage", 1628, 4 },
	{ "damageConeAngle", 1632, 6 },
	{ "projectileSpeed", 1636, 4 },
	{ "projectileSpeedUp", 1640, 4 },
	{ "projectileSpeedForward", 1644, 4 },
	{ "projectileActivateDist", 1648, 4 },
	{ "projectileLifetime", 1652, 6 },
	{ "timeToAccelerate", 1656, 6 },
	{ "projectileCurvature", 1660, 6 },
	{ "projectileModel", 1664, 9 },
	{ "projExplosionType", 1668, 18 },
	{ "projExplosionEffect", 1672, 8 },
	{ "projExplosionEffectForceNormalUp", 1676, 5 },
	{ "projExplosionSound", 1684, 11 },
	{ "projDudEffect", 1680, 8 },
	{ "projDudSound", 1688, 11 },
	{ "projImpactExplode", 1700, 5 },
	{ "mortarShellSound", 1692, 11 },
	{ "tankShellSound", 1696, 11 },
	{ "stickiness", 1704, 24 },
	{ "hasDetonator", 1708, 5 },
	{ "timedDetonation", 1712, 5 },
	{ "rotate", 1716, 5 },
	{ "holdButtonToThrow", 1720, 5 },
	{ "freezeMovementWhenFiring", 1724, 5 },
	{ "lowAmmoWarningThreshold", 1728, 6 },
	{ "parallelDefaultBounce", 1732, 6 },
	{ "parallelBarkBounce", 1736, 6 },
	{ "parallelBrickBounce", 1740, 6 },
	{ "parallelCarpetBounce", 1744, 6 },
	{ "parallelClothBounce", 1748, 6 },
	{ "parallelConcreteBounce", 1752, 6 },
	{ "parallelDirtBounce", 1756, 6 },
	{ "parallelFleshBounce", 1760, 6 },
	{ "parallelFoliageBounce", 1764, 6 },
	{ "parallelGlassBounce", 1768, 6 },
	{ "parallelGrassBounce", 1772, 6 },
	{ "parallelGravelBounce", 1776, 6 },
	{ "parallelIceBounce", 1780, 6 },
	{ "parallelMetalBounce", 1784, 6 },
	{ "parallelMudBounce", 1788, 6 },
	{ "parallelPaperBounce", 1792, 6 },
	{ "parallelPlasterBounce", 1796, 6 },
	{ "parallelRockBounce", 1800, 6 },
	{ "parallelSandBounce", 1804, 6 },
	{ "parallelSnowBounce", 1808, 6 },
	{ "parallelWaterBounce", 1812, 6 },
	{ "parallelWoodBounce", 1816, 6 },
	{ "parallelAsphaltBounce", 1820, 6 },
	{ "parallelCeramicBounce", 1824, 6 },
	{ "parallelPlasticBounce", 1828, 6 },
	{ "parallelRubberBounce", 1832, 6 },
	{ "parallelCushionBounce", 1836, 6 },
	{ "parallelFruitBounce", 1840, 6 },
	{ "parallelPaintedMetalBounce", 1844, 6 },
	{ "perpendicularDefaultBounce", 1856, 6 },
	{ "perpendicularBarkBounce", 1860, 6 },
	{ "perpendicularBrickBounce", 1864, 6 },
	{ "perpendicularCarpetBounce", 1868, 6 },
	{ "perpendicularClothBounce", 1872, 6 },
	{ "perpendicularConcreteBounce", 1876, 6 },
	{ "perpendicularDirtBounce", 1880, 6 },
	{ "perpendicularFleshBounce", 1884, 6 },
	{ "perpendicularFoliageBounce", 1888, 6 },
	{ "perpendicularGlassBounce", 1892, 6 },
	{ "perpendicularGrassBounce", 1896, 6 },
	{ "perpendicularGravelBounce", 1900, 6 },
	{ "perpendicularIceBounce", 1904, 6 },
	{ "perpendicularMetalBounce", 1908, 6 },
	{ "perpendicularMudBounce", 1912, 6 },
	{ "perpendicularPaperBounce", 1916, 6 },
	{ "perpendicularPlasterBounce", 1920, 6 },
	{ "perpendicularRockBounce", 1924, 6 },
	{ "perpendicularSandBounce", 1928, 6 },
	{ "perpendicularSnowBounce", 1932, 6 },
	{ "perpendicularWaterBounce", 1936, 6 },
	{ "perpendicularWoodBounce", 1940, 6 },
	{ "perpendicularAsphaltBounce", 1944, 6 },
	{ "perpendicularCeramicBounce", 1824, 6 },
	{ "perpendicularPlasticBounce", 1828, 6 },
	{ "perpendicularRubberBounce", 1832, 6 },
	{ "perpendicularCushionBounce", 1960, 6 },
	{ "perpendicularFruitBounce", 1964, 6 },
	{ "perpendicularPaintedMetalBounce", 1968, 6 },
	{ "projTrailEffect", 1980, 8 },
	{ "projectileRed", 1984, 6 },
	{ "projectileGreen", 1988, 6 },
	{ "projectileBlue", 1992, 6 },
	{ "guidedMissileType", 1996, 22 },
	{ "maxSteeringAccel", 2000, 6 },
	{ "projIgnitionDelay", 2004, 4 },
	{ "projIgnitionEffect", 2008, 8 },
	{ "projIgnitionSound", 2012, 11 },
	{ "tagFx_preparationEffect", 2468, 8 },
	{ "tagFlash_preparationEffect", 2472, 8 },
	{ "adsTransInTime", 1392, 7 },
	{ "adsTransOutTime", 1396, 7 },
	{ "adsIdleAmount", 1400, 6 },
	{ "adsIdleSpeed", 1408, 6 },
	{ "adsZoomFov", 1296, 6 },
	{ "adsZoomInFrac", 1300, 6 },
	{ "adsZoomOutFrac", 1304, 6 },
	{ "adsOverlayShader", 1308, 10 },
	{ "adsOverlayShaderLowRes", 1312, 10 },
	{ "adsOverlayReticle", 1316, 14 },
	{ "adsOverlayInterface", 1320, 25 },
	{ "adsOverlayWidth", 1324, 6 },
	{ "adsOverlayHeight", 1328, 6 },
	{ "adsBobFactor", 1332, 6 },
	{ "adsViewBobMult", 1336, 6 },
	{ "adsAimPitch", 2016, 6 },
	{ "adsCrosshairInFrac", 2020, 6 },
	{ "adsCrosshairOutFrac", 2024, 6 },
	{ "adsReloadTransTime", 2216, 7 },
	{ "adsGunKickReducedKickBullets", 2028, 4 },
	{ "adsGunKickReducedKickPercent", 2032, 6 },
	{ "adsGunKickPitchMin", 2036, 6 },
	{ "adsGunKickPitchMax", 2040, 6 },
	{ "adsGunKickYawMin", 2044, 6 },
	{ "adsGunKickYawMax", 2048, 6 },
	{ "adsGunKickAccel", 2052, 6 },
	{ "adsGunKickSpeedMax", 2056, 6 },
	{ "adsGunKickSpeedDecay", 2060, 6 },
	{ "adsGunKickStaticDecay", 2064, 6 },
	{ "adsViewKickPitchMin", 2068, 6 },
	{ "adsViewKickPitchMax", 2072, 6 },
	{ "adsViewKickYawMin", 2076, 6 },
	{ "adsViewKickYawMax", 2080, 6 },
	{ "adsViewKickCenterSpeed", 2084, 6 },
	{ "adsSpread", 2096, 6 },
	{ "guidedMissileType", 1996, 22 },
	{ "hipSpreadStandMin", 1340, 6 },
	{ "hipSpreadDuckedMin", 1344, 6 },
	{ "hipSpreadProneMin", 1348, 6 },
	{ "hipSpreadMax", 1352, 6 },
	{ "hipSpreadDuckedMax", 1356, 6 },
	{ "hipSpreadProneMax", 1360, 6 },
	{ "hipSpreadDecayRate", 1364, 6 },
	{ "hipSpreadFireAdd", 1368, 6 },
	{ "hipSpreadTurnAdd", 1372, 6 },
	{ "hipSpreadMoveAdd", 1376, 6 },
	{ "hipSpreadDuckedDecay", 1380, 6 },
	{ "hipSpreadProneDecay", 1384, 6 },
	{ "hipReticleSidePos", 1388, 6 },
	{ "hipIdleAmount", 1404, 6 },
	{ "hipIdleSpeed", 1412, 6 },
	{ "hipGunKickReducedKickBullets", 2100, 4 },
	{ "hipGunKickReducedKickPercent", 2104, 6 },
	{ "hipGunKickPitchMin", 2108, 6 },
	{ "hipGunKickPitchMax", 2112, 6 },
	{ "hipGunKickYawMin", 2116, 6 },
	{ "hipGunKickYawMax", 2120, 6 },
	{ "hipGunKickAccel", 2124, 6 },
	{ "hipGunKickSpeedMax", 2128, 6 },
	{ "hipGunKickSpeedDecay", 2132, 6 },
	{ "hipGunKickStaticDecay", 2136, 6 },
	{ "hipViewKickPitchMin", 2140, 6 },
	{ "hipViewKickPitchMax", 2144, 6 },
	{ "hipViewKickYawMin", 2148, 6 },
	{ "hipViewKickYawMax", 2152, 6 },
	{ "hipViewKickCenterSpeed", 2156, 6 },
	{ "leftArc", 2220, 6 },
	{ "rightArc", 2224, 6 },
	{ "topArc", 2228, 6 },
	{ "bottomArc", 2232, 6 },
	{ "accuracy", 2236, 6 },
	{ "aiSpread", 2240, 6 },
	{ "playerSpread", 2244, 6 },
	{ "maxVertTurnSpeed", 2256, 6 },
	{ "maxHorTurnSpeed", 2260, 6 },
	{ "minVertTurnSpeed", 2248, 6 },
	{ "minHorTurnSpeed", 2252, 6 },
	{ "pitchConvergenceTime", 2264, 6 },
	{ "yawConvergenceTime", 2268, 6 },
	{ "suppressionTime", 2272, 6 },
	{ "maxRange", 2276, 6 },
	{ "animHorRotateInc", 2280, 6 },
	{ "playerPositionDist", 2284, 6 },
	{ "stance", 376, 17 },
	{ "useHintString", 2288, 0 },
	{ "dropHintString", 2292, 0 },
	{ "horizViewJitter", 2304, 6 },
	{ "vertViewJitter", 2308, 6 },
	{ "fightDist", 2168, 6 },
	{ "maxDist", 2172, 6 },
	{ "aiVsAiAccuracyGraph", 2176, 0 },
	{ "aiVsPlayerAccuracyGraph", 2180, 0 },
	{ "locNone", 2352, 6 },
	{ "locHelmet", 2356, 6 },
	{ "locHead", 2360, 6 },
	{ "locNeck", 2364, 6 },
	{ "locTorsoUpper", 2368, 6 },
	{ "locTorsoLower", 2372, 6 },
	{ "locRightArmUpper", 2376, 6 },
	{ "locRightArmLower", 2384, 6 },
	{ "locRightHand", 2392, 6 },
	{ "locLeftArmUpper", 2380, 6 },
	{ "locLeftArmLower", 2388, 6 },
	{ "locLeftHand", 2396, 6 },
	{ "locRightLegUpper", 2400, 6 },
	{ "locRightLegLower", 2408, 6 },
	{ "locRightFoot", 2416, 6 },
	{ "locLeftLegUpper", 2404, 6 },
	{ "locLeftLegLower", 2412, 6 },
	{ "locLeftFoot", 2420, 6 },
	{ "locGun", 2424, 6 },
	{ "fireRumble", 2428, 0 },
	{ "meleeImpactRumble", 2432, 0 },
	{ "adsDofStart", 2436, 6 },
	{ "adsDofEnd", 2440, 6 },
	{ "flameTableFirstPerson", 2452, 0 },
	{ "flameTableThirdPerson", 2456, 0 },
};

cspField_t flameTableFields[] =
{
	{ "flameVar_streamChunkGravityStart", 0, 6 },
	{ "flameVar_streamChunkGravityEnd", 4, 6 },
	{ "flameVar_streamChunkMaxSize", 8, 6 },
	{ "flameVar_streamChunkStartSize", 12, 6 },
	{ "flameVar_streamChunkEndSize", 16, 6 },
	{ "flameVar_streamChunkStartSizeRand", 20, 6 },
	{ "flameVar_streamChunkEndSizeRand", 24, 6 },
	{ "flameVar_streamChunkDistScalar", 28, 6 },
	{ "flameVar_streamChunkDistSwayScale", 32, 6 },
	{ "flameVar_streamChunkDistSwayVelMax", 36, 6 },
	{ "flameVar_streamChunkSpeed", 40, 6 },
	{ "flameVar_streamChunkDecel", 44, 6 },
	{ "flameVar_streamChunkVelocityAddScale", 48, 6 },
	{ "flameVar_streamChunkDuration", 52, 6 },
	{ "flameVar_streamChunkDurationScaleMaxVel", 56, 6 },
	{ "flameVar_streamChunkDurationVelScalar", 60, 6 },
	{ "flameVar_streamChunkSizeSpeedScale", 64, 6 },
	{ "flameVar_streamChunkSizeAgeScale", 68, 6 },
	{ "flameVar_streamChunkSpawnFireIntervalStart", 72, 6 },
	{ "flameVar_streamChunkSpawnFireIntervalEnd", 76, 6 },
	{ "flameVar_streamChunkSpawnFireMinLifeFrac", 80, 6 },
	{ "flameVar_streamChunkSpawnFireMaxLifeFrac", 84, 6 },
	{ "flameVar_streamChunkFireMinLifeFrac", 88, 6 },
	{ "flameVar_streamChunkFireMinLifeFracStart", 92, 6 },
	{ "flameVar_streamChunkFireMinLifeFracEnd", 96, 6 },
	{ "flameVar_streamChunkDripsMinLifeFrac", 100, 6 },
	{ "flameVar_streamChunkDripsMinLifeFracStart", 104, 6 },
	{ "flameVar_streamChunkDripsMinLifeFracEnd", 108, 6 },
	{ "flameVar_streamChunkRotationRange", 112, 6 },
	{ "flameVar_streamSizeRandSinWave", 116, 6 },
	{ "flameVar_streamSizeRandCosWave", 120, 6 },
	{ "flameVar_streamDripsChunkInterval", 124, 6 },
	{ "flameVar_streamDripsChunkMinFrac", 128, 6 },
	{ "flameVar_streamDripsChunkRandFrac", 132, 6 },
	{ "flameVar_streamSmokeChunkInterval", 136, 6 },
	{ "flameVar_streamSmokeChunkMinFrac", 140, 6 },
	{ "flameVar_streamSmokeChunkRandFrac", 144, 6 },
	{ "flameVar_streamChunkCullDistSizeFrac", 148, 6 },
	{ "flameVar_streamChunkCullMinLife", 152, 6 },
	{ "flameVar_streamChunkCullMaxLife", 156, 6 },
	{ "flameVar_streamFuelSizeStart", 160, 6 },
	{ "flameVar_streamFuelSizeEnd", 164, 6 },
	{ "flameVar_streamFuelLength", 168, 6 },
	{ "flameVar_streamFuelNumSegments", 172, 6 },
	{ "flameVar_streamFuelAnimLoopTime", 176, 6 },
	{ "flameVar_streamFlameSizeStart", 180, 6 },
	{ "flameVar_streamFlameSizeEnd", 184, 6 },
	{ "flameVar_streamFlameLength", 188, 6 },
	{ "flameVar_streamFlameNumSegments", 192, 6 },
	{ "flameVar_streamFlameAnimLoopTime", 196, 6 },
	{ "flameVar_streamPrimaryLightRadius", 200, 6 },
	{ "flameVar_streamPrimaryLightRadiusFlutter", 204, 6 },
	{ "flameVar_streamPrimaryLightR", 208, 6 },
	{ "flameVar_streamPrimaryLightG", 212, 6 },
	{ "flameVar_streamPrimaryLightB", 216, 6 },
	{ "flameVar_streamPrimaryLightFlutterR", 220, 6 },
	{ "flameVar_streamPrimaryLightFlutterG", 224, 6 },
	{ "flameVar_streamPrimaryLightFlutterB", 228, 6 },
	{ "flameVar_fireLife", 232, 6 },
	{ "flameVar_fireLifeRand", 236, 6 },
	{ "flameVar_fireSpeedScale", 240, 6 },
	{ "flameVar_fireSpeedScaleRand", 244, 6 },
	{ "flameVar_fireVelocityAddZ", 248, 6 },
	{ "flameVar_fireVelocityAddZRand", 252, 6 },
	{ "flameVar_fireVelocityAddSideways", 256, 6 },
	{ "flameVar_fireGravity", 260, 6 },
	{ "flameVar_fireGravityEnd", 264, 6 },
	{ "flameVar_fireMaxRotVel", 268, 6 },
	{ "flameVar_fireFriction", 272, 6 },
	{ "flameVar_fireEndSizeAdd", 276, 6 },
	{ "flameVar_fireStartSizeScale", 280, 6 },
	{ "flameVar_fireEndSizeScale", 284, 6 },
	{ "flameVar_dripsLife", 288, 6 },
	{ "flameVar_dripsLifeRand", 292, 6 },
	{ "flameVar_dripsSpeedScale", 296, 6 },
	{ "flameVar_dripsSpeedScaleRand", 300, 6 },
	{ "flameVar_dripsVelocityAddZ", 304, 6 },
	{ "flameVar_dripsVelocityAddZRand", 308, 6 },
	{ "flameVar_dripsVelocityAddSideways", 312, 6 },
	{ "flameVar_dripsGravity", 316, 6 },
	{ "flameVar_dripsGravityEnd", 320, 6 },
	{ "flameVar_dripsMaxRotVel", 324, 6 },
	{ "flameVar_dripsFriction", 328, 6 },
	{ "flameVar_dripsEndSizeAdd", 332, 6 },
	{ "flameVar_dripsStartSizeScale", 336, 6 },
	{ "flameVar_dripsEndSizeScale", 340, 6 },
	{ "flameVar_smokeLife", 344, 6 },
	{ "flameVar_smokeLifeRand", 348, 6 },
	{ "flameVar_smokeSpeedScale", 352, 6 },
	{ "flameVar_smokeVelocityAddZ", 356, 6 },
	{ "flameVar_smokeGravity", 360, 6 },
	{ "flameVar_smokeGravityEnd", 364, 6 },
	{ "flameVar_smokeMaxRotation", 368, 6 },
	{ "flameVar_smokeMaxRotVel", 372, 6 },
	{ "flameVar_smokeFriction", 376, 6 },
	{ "flameVar_smokeEndSizeAdd", 380, 6 },
	{ "flameVar_smokeStartSizeAdd", 384, 6 },
	{ "flameVar_smokeOriginSizeOfsZScale", 388, 6 },
	{ "flameVar_smokeOriginOfsZ", 392, 6 },
	{ "flameVar_smokeFadein", 396, 6 },
	{ "flameVar_smokeFadeout", 400, 6 },
	{ "flameVar_smokeMaxAlpha", 404, 6 },
	{ "flameVar_smokeBrightness", 408, 6 },
	{ "flameVar_smokeOriginOffset", 412, 6 },
	{ "flameVar_collisionSpeedScale", 416, 6 },
	{ "flameVar_collisionVolumeScale", 420, 6 },
	{ "name", 424, 0 },
	{ "fire", 428, 10 },
	{ "smoke", 432, 10 },
	{ "heat", 436, 10 },
	{ "drips", 440, 10 },
	{ "streamFuel", 444, 10 },
	{ "streamFuel2", 448, 10 },
	{ "streamFlame", 452, 10 },
	{ "streamFlame2", 456, 10 },
	{ "flameOffLoopSound", 460, 11 },
	{ "flameIgniteSound", 464, 11 },
	{ "flameOnLoopSound", 468, 11 },
	{ "flameCooldownSound", 472, 11 },
};

static int g_playerAnimTypeNamesCount = 0;
static int g_adsAnimTypeIndex = 0;
int g_sniperAnimTypeIndex = 0;
flameTable *bg_flameTables[MAX_FLAME_TABLES] = { 0 };
int g_briefcaseAnimTypeIndex = 0;
int g_reviveeAnimTypeIndex = 0;
int surfaceTypeSoundListCount = 0;
static WeaponDef defaultWeaponDef = { 0 };
static int bg_defaultWeaponLoaded = 0;
static char *g_playerAnimTypeNames[MAX_PLAYER_ANIM_TYPES] = { 0 };
SurfaceTypeSoundList surfaceTypeSoundLists[MAX_SURFACE_TYPE_SOUND_LISTS] = { 0 };
unsigned int bg_nextParseFlameTableIndex = 0;

// Dead-code reconstruction (not original source)
extern const char g_weaponDebugWriteMode[2] = "w";

#define BG_SURF_TYPECOUNT 31
#define BG_MAX_HIDE_TAGS 8
#define BG_MAX_NOTETRACK_SOUND_MAP 20
#define BG_SL_ALLOC_TYPE_WEAPON 10

/*
=============
BG_LoadPlayerAnimTypes
=============
*/
void BG_LoadPlayerAnimTypes( void )
{
	const char *filebuf;
	const char *text_p;
	const char *token;

	g_playerAnimTypeNamesCount = 0;
	g_reviveeAnimTypeIndex = -1;
	filebuf = Com_LoadRawTextFile( "mp/playeranimtypes.txt" );
	if ( !filebuf )
		Com_Error( ERR_DROP, "Couldn't load file '%s'", "mp/playeranimtypes.txt" );

	text_p = filebuf;
	Com_BeginParseSession( "BG_AnimParseAnimScript" );
	for ( token = Com_Parse( &text_p ); token && *token; token = Com_Parse( &text_p ) )
	{
		if ( (unsigned int)g_playerAnimTypeNamesCount >= MAX_PLAYER_ANIM_TYPES )
			Com_Error( ERR_DROP, "Player anim type array size exceeded" );
		g_playerAnimTypeNames[g_playerAnimTypeNamesCount] = (char *)Hunk_AllocInternal( strlen( token ) + 1 );
		strcpy( g_playerAnimTypeNames[g_playerAnimTypeNamesCount], token );
		if ( !strcmp( token, "revivee" ) )
			g_reviveeAnimTypeIndex = g_playerAnimTypeNamesCount;
		else if ( !strcmp( token, "sniper" ) )
			g_sniperAnimTypeIndex = g_playerAnimTypeNamesCount;
		else if ( !strcmp( token, "briefcase" ) )
			g_briefcaseAnimTypeIndex = g_playerAnimTypeNamesCount;
		g_playerAnimTypeNamesCount++;
	}
	Com_EndParseSession();
	Com_UnloadRawTextFile( filebuf );
}

static int Weapon_GetStringArrayIndex( const char *value, const char **stringArray, int arraySize )
{
	int i;

	for ( i = 0; i < arraySize; i++ )
	{
		if ( !I_stricmp( value, stringArray[i] ) )
			return i;
	}
	return -1;
}

/*
=============
BG_RegisterSurfaceTypeSounds
=============
*/
static snd_alias_list_t **BG_RegisterSurfaceTypeSounds( const char *surfaceSoundBase )
{
	int i;
	snd_alias_list_t **soundAliasList;
	snd_alias_list_t *defaultAlias;
	char aliasName[256];

	if ( !*surfaceSoundBase )
		return NULL;

	for ( i = 0; i < surfaceTypeSoundListCount; i++ )
	{
		if ( !I_strcmp( surfaceTypeSoundLists[i].surfaceSoundBase, surfaceSoundBase ) )
			return surfaceTypeSoundLists[i].soundAliasList;
	}

	if ( surfaceTypeSoundListCount == MAX_SURFACE_TYPE_SOUND_LISTS )
		Com_Error( ERR_DROP, "Exceeded MAX_SURFACE_TYPE_SOUND_LISTS (%d)", MAX_SURFACE_TYPE_SOUND_LISTS );

	soundAliasList = (snd_alias_list_t **)Hunk_AllocLowInternal( BG_SURF_TYPECOUNT * sizeof( snd_alias_list_t * ) );
	Com_sprintf( aliasName, sizeof( aliasName ), "%s_default", surfaceSoundBase );
	defaultAlias = Com_FindSoundAlias( aliasName );
	for ( i = 0; i < BG_SURF_TYPECOUNT; i++ )
	{
		Com_sprintf( aliasName, sizeof( aliasName ), "%s_%s", surfaceSoundBase, Com_SurfaceTypeToName( i ) );
		soundAliasList[i] = Com_FindSoundAlias( aliasName );
		if ( !soundAliasList[i] )
			soundAliasList[i] = defaultAlias;
	}

	surfaceTypeSoundLists[surfaceTypeSoundListCount].surfaceSoundBase = (char *)Hunk_AllocLowInternal( strlen( surfaceSoundBase ) + 1 );
	strcpy( surfaceTypeSoundLists[surfaceTypeSoundListCount].surfaceSoundBase, surfaceSoundBase );
	surfaceTypeSoundLists[surfaceTypeSoundListCount].soundAliasList = soundAliasList;
	surfaceTypeSoundListCount++;
	return soundAliasList;
}

/*
=============
BG_ParseWeaponDefSpecificFieldType
=============
*/
static int BG_ParseWeaponDefSpecificFieldType( unsigned char *pStruct, const char *pValue, const int iFieldType, const int iFieldOffset )
{
	WeaponDef *weapDef = (WeaponDef *)pStruct;

	switch ( iFieldType )
	{
	case WFT_WEAPONTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapTypeNames, WEAPTYPE_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->weapType = (weapType_t)idx;
		return 1;
	}
	case WFT_WEAPONCLASS:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapClassNames, WEAPCLASS_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon class \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->weapClass = (weapClass_t)idx;
		return 1;
	}
	case WFT_OVERLAYRETICLE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapOverlayReticleNames, WEAPOVERLAYRETICLE_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon overlay reticle \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->overlayReticle = (weapOverlayReticle_t)idx;
		return 1;
	}
	case WFT_INVENTORYTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapInventoryTypeNames, WEAPINVENTORYCOUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon inventory type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->inventoryType = (weapInventoryType_t)idx;
		return 1;
	}
	case WFT_FIRETYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapFireTypeNames, WEAPON_FIRETYPECOUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon fire type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->fireType = (weapFireType_t)idx;
		return 1;
	}
	case WFT_CLIPTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapClipTypeNames, WEAPON_CLIPTYPECOUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon clip type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->clipType = (weapClipType_t)idx;
		return 1;
	}
	case WFT_PENETRATE_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, penetrateTypeNames, PENETRATE_TYPE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown penetration type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->penetrateType = (PenetrateType)idx;
		return 1;
	}
	case WFT_IMPACT_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, impactTypeNames, IMPACT_TYPE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown impact type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->impactType = (ImpactType)idx;
		return 1;
	}
	case WFT_STANCE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szWeapStanceNames, WEAPSTANCE_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon stance \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->stance = (weapStance_t)idx;
		return 1;
	}
	case WFT_PROJ_EXPLOSION:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, szProjectileExplosionNames, WEAPPROJEXP_NUM );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown projectile explosion \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->projExplosion = (weapProjExposion_t)idx;
		return 1;
	}
	case WFT_OFFHAND_CLASS:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, offhandClassNames, OFFHAND_CLASS_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown offhand class \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->offhandClass = (OffhandClass)idx;
		return 1;
	}
	case WFT_ANIMTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, (const char **)g_playerAnimTypeNames, g_playerAnimTypeNamesCount );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown playerAnimType \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->playerAnimType = idx;
		return 1;
	}
	case WFT_ACTIVE_RETICLE_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, activeReticleNames, VEH_ACTIVE_RETICLE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown activeReticleType \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->activeReticleType = (activeReticleType_t)idx;
		return 1;
	}
	case WFT_BOUNCE_SOUND:
		weapDef->bounceSound = BG_RegisterSurfaceTypeSounds( pValue );
		return 1;
	case WFT_GUIDED_MISSILE_TYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, guidedMissileNames, MISSILE_GUIDANCE_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown guided missile type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->guidedMissileType = (guidedMissileType_t)idx;
		return 1;
	}
	case WFT_STICKINESS:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, stickinessNames, WEAPSTICKINESS_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon stickiness \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->stickiness = (WeapStickinessType)idx;
		return 1;
	}
	case WFT_OVERLAYINTERFACE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, overlayInterfaceNames, WEAPOVERLAYINTERFACECOUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown weapon ads overlay interface \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->overlayInterface = (WeapOverlayInteface_t)idx;
		return 1;
	}
	case WFT_AMMOCOUNTER_CLIPTYPE:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, ammoCounterClipNames, AMMO_COUNTER_CLIP_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown ammoCounter clip type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->ammoCounterClip = (ammoCounterClipType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_HUD:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->hudIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_AMMOCOUNTER:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->ammoCounterIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_KILL:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->killIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_ICONRATIO_DPAD:
	{
		int idx = Weapon_GetStringArrayIndex( pValue, weapIconRatioNames, WEAPON_ICON_RATIO_COUNT );
		if ( idx < 0 )
			Com_Error( ERR_DROP, "Unknown icon ratio type \"%s\" in \"%s\"\n", pValue, weapDef->szInternalName );
		weapDef->dpadIconRatio = (weaponIconRatioType_t)idx;
		return 1;
	}
	case WFT_HIDETAGS:
	{
		int count = 0;
		const char *buf = pValue;
		const char *token = Com_Parse( &buf );
		while ( buf )
		{
			if ( count >= BG_MAX_HIDE_TAGS )
				Com_Error( ERR_DROP, "maximum hide tags (%s) exceeded: %i > %i", token, count, BG_MAX_HIDE_TAGS );
			weapDef->hideTags[count] = SL_GetStringOfSize( token, 0, strlen( token ) + 1, BG_SL_ALLOC_TYPE_WEAPON );
			weapDef->hideTags[count] = SL_ConvertToLowercase( weapDef->hideTags[count], 0, BG_SL_ALLOC_TYPE_WEAPON );
			count++;
			token = Com_Parse( &buf );
		}
		break;
	}
	case WFT_NOTETRACKSOUNDMAP:
	{
		int count = 0;
		const char *buf = pValue;
		char keyName[MAX_QPATH];
		keyName[0] = '\0';
		const char *token = Com_Parse( &buf );
		while ( buf )
		{
			if ( count >= BG_MAX_NOTETRACK_SOUND_MAP )
				Com_Error( ERR_DROP, "Max notetrack-to-sound mappings (%i) exceeded with entry \"%s\".\n", BG_MAX_NOTETRACK_SOUND_MAP, token );
			if ( !keyName[0] )
			{
				int len = strlen( token );
				if ( len >= MAX_QPATH - 1 )
					Com_Error( ERR_DROP, "Notetrack-to-sound: keyname \"%s\" is too long (length %i/%i).\n", token, len, MAX_QPATH - 1 );
				strcpy( keyName, token );
			}
			else
			{
				weapDef->notetrackSoundMapKeys[count] = SL_GetLowercaseString( keyName, 0 );
				weapDef->notetrackSoundMapValues[count] = SL_GetLowercaseString( token, 0 );
				count++;
				keyName[0] = '\0';
			}
			token = Com_Parse( &buf );
		}
		if ( keyName[0] )
			Com_PrintWarning( CON_CHANNEL_DONT_FILTER, "Notetrack-to-Sound: Weapon '%s' has bad entry; notetrack '%s' doesn't have a corresponding sound.\n", weapDef->szInternalName, keyName );
		break;
	}
	default:
		Com_Error( ERR_DROP, "Bad field type %i in %s\n", iFieldType, weapDef->szInternalName );
		return 0;
	}
	return 1;
}

/*
=============
BG_SetupTransitionTimes
=============
*/
static void BG_SetupTransitionTimes( WeaponDef *weapDef )
{
	if ( weapDef->iAdsTransInTime > 0 )
		weapDef->fOOPosAnimLength[0] = 1.0f / (float)weapDef->iAdsTransInTime;
	else
		weapDef->fOOPosAnimLength[0] = 1.0f / 300.0f;

	if ( weapDef->iAdsTransOutTime > 0 )
		weapDef->fOOPosAnimLength[1] = 1.0f / (float)weapDef->iAdsTransOutTime;
	else
		weapDef->fOOPosAnimLength[1] = 1.0f / 500.0f;
}

static void BG_CheckWeaponDamageRanges( WeaponDef *weapDef )
{
	if ( weapDef->fMaxDamageRange <= 0.0f )
		weapDef->fMaxDamageRange = 999999.0f;
	if ( weapDef->fMinDamageRange <= 0.0f )
		weapDef->fMinDamageRange = 999999.125f;
}

static void BG_CheckProjectileValues( WeaponDef *weaponDef )
{
	if ( (float)weaponDef->iProjectileSpeed <= 0.0f )
		Com_Error( ERR_DROP, "Projectile speed for WeapType %s must be greater than 0.0", weaponDef->szDisplayName );
	if ( weaponDef->destabilizationCurvatureMax >= 1000000000.0 || weaponDef->destabilizationCurvatureMax < 0.0f )
		Com_Error( ERR_DROP, "Destabilization angle for for WeapType %s must be between 0 and 45 degrees", weaponDef->szDisplayName );
	if ( weaponDef->destabilizationRateTime < 0.0f )
		Com_Error( ERR_DROP, "Destabilization rate time for for WeapType %s must be non-negative", weaponDef->szDisplayName );
}

void SetConfigString( char **ppszDest, const char *pszSrc )
{
	char *dest;

	if ( !*pszSrc )
	{
		*ppszDest = "";
		return;
	}
	dest = (char *)Hunk_AllocLowAlignInternal( strlen( pszSrc ) + 1, 1 );
	strcpy( dest, pszSrc );
	*ppszDest = dest;
}

static void SetConfigString2( unsigned char *pStruct, const char *pValue )
{
	SetConfigString( (char **)pStruct, pValue );
}

static void InitWeaponDef( WeaponDef *weapDef )
{
	int i;
	const cspField_t *pField;

	weapDef->szInternalName = "";
	for ( i = 0, pField = weaponDefFields; i < (int)( ARRAY_COUNT( weaponDefFields ) ); i++, pField++ )
	{
		if ( pField->iFieldType == 0 )
			*(const char **)( (unsigned char *)weapDef + pField->iOffset ) = "";
	}
}

static void InitFlameTable( flameTable *fTable )
{
	int i;
	const cspField_t *pField;

	for ( i = 0, pField = flameTableFields; i < (int)( sizeof( flameTableFields ) / sizeof( flameTableFields[0] ) ); i++, pField++ )
	{
		if ( pField->iFieldType == 0 )
			*(const char **)( (unsigned char *)fTable + pField->iOffset ) = "";
	}
}

/*
=============
BG_IsFlameWeaponDef
=============
*/
// Dead-code reconstruction (not original source)
bool BG_IsFlameWeaponDef( const WeaponDef *weapDef )
{
	if ( !weapDef )
		return false;
	if ( weapDef->weapType != WEAPTYPE_BULLET && weapDef->weapType != WEAPTYPE_PROJECTILE )
		return false;
	return weapDef->flameTableFirstPerson != NULL || weapDef->flameTableThirdPerson != NULL;
}

flameTable *BG_LoadFlameTableInternal( const char *folder, const char *name )
{
	int f;
	int fileLength;
	const char *header = "FLAMETABLEFILE";
	size_t headerLen;
	flameTable *fTable;
	char szFileName[MAX_QPATH];
	char szBuffer[10240];

	headerLen = strlen( header );
	fTable = (flameTable *)Hunk_AllocLowInternal( sizeof( flameTable ) );
	InitFlameTable( fTable );
	Com_sprintf( szFileName, sizeof( szFileName ), "weapons/%s/%s", folder, name );
	fileLength = FS_FOpenFileByMode( szFileName, &f, FS_READ );
	if ( fileLength < 0 )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: Could not load flametable file '%s'\n", szFileName );
		return NULL;
	}
	FS_Read( szBuffer, headerLen, f );
	szBuffer[headerLen] = '\0';
	if ( strncmp( szBuffer, header, headerLen ) )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" does not appear to be a flametable file\n", szFileName );
		FS_FCloseFile( f );
		return NULL;
	}
	if ( fileLength - headerLen >= sizeof( szBuffer ) )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" Is too long of a flametable file to parse (fileLength = %d identifierLength = %d)\n", szFileName, fileLength, headerLen );
		FS_FCloseFile( f );
		return NULL;
	}
	memset( szBuffer, 0, sizeof( szBuffer ) );
	FS_Read( szBuffer, fileLength - headerLen, f );
	szBuffer[fileLength - headerLen] = '\0';
	FS_FCloseFile( f );
	if ( !Info_Validate( szBuffer ) )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" is not a valid flametable file\n", szFileName );
		return NULL;
	}
	SetConfigString( (char **)&fTable->name, name );
	if ( !ParseConfigStringToStructCustomSize( (unsigned char *)fTable, flameTableFields, sizeof( flameTableFields ) / sizeof( flameTableFields[0] ), szBuffer, 0, NULL, SetConfigString2 ) )
		return NULL;
	bg_flameTables[bg_nextParseFlameTableIndex++] = fTable;
	return fTable;
}

flameTable *BG_RegisterFlameTable( const char *folder, const char *name )
{
	unsigned int i;

	for ( i = 0; i < bg_nextParseFlameTableIndex; i++ )
	{
		if ( !I_stricmp( bg_flameTables[i]->name, name ) )
			return bg_flameTables[i];
	}
	return BG_LoadFlameTableInternal( folder, name );
}

/*
=============
BG_LoadWeaponDefInternal
=============
*/
WeaponDef *BG_LoadWeaponDefInternal( const char *folder, const char *name )
{
	int f;
	int fileLength;
	const char *header = "WEAPONFILE";
	size_t headerLen;
	WeaponDef *weapDef;
	char szFileName[MAX_QPATH];
	char szBuffer[10240];

	headerLen = strlen( header );
	weapDef = (WeaponDef *)Hunk_AllocLowInternal( sizeof( WeaponDef ) );
	InitWeaponDef( weapDef );
	Com_sprintf( szFileName, sizeof( szFileName ), "weapons/%s/%s", folder, name );
	fileLength = FS_FOpenFileByMode( szFileName, &f, FS_READ );
	if ( fileLength < 0 )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: Could not load weapon file '%s'\n", szFileName );
		return NULL;
	}
	FS_Read( szBuffer, headerLen, f );
	szBuffer[headerLen] = '\0';
	if ( strncmp( szBuffer, header, headerLen ) )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" does not appear to be a weapon file\n", szFileName );
		FS_FCloseFile( f );
		return NULL;
	}
	if ( fileLength - headerLen >= sizeof( szBuffer ) )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" Is too long of a weapon file to parse (fileLength = %d identifierLength = %d)\n", szFileName, fileLength, headerLen );
		FS_FCloseFile( f );
		return NULL;
	}
	memset( szBuffer, 0, sizeof( szBuffer ) );
	FS_Read( szBuffer, fileLength - headerLen, f );
	szBuffer[fileLength - headerLen] = '\0';
	FS_FCloseFile( f );
	if ( !Info_Validate( szBuffer ) )
	{
		Com_PrintWarning( CON_CHANNEL_PLAYERWEAP, "WARNING: \"%s\" is not a valid weapon file\n", szFileName );
		return NULL;
	}
	SetConfigString( (char **)&weapDef->szInternalName, name );
	if ( !ParseConfigStringToStructCustomSize( (unsigned char *)weapDef, weaponDefFields, ARRAY_COUNT( weaponDefFields ), szBuffer, WFT_NUM_FIELD_TYPES, BG_ParseWeaponDefSpecificFieldType, SetConfigString2 ) )
		return NULL;
	weapDef->flameTableFirstPersonPtr = NULL;
	weapDef->flameTableThirdPersonPtr = NULL;
	bg_nextParseFlameTableIndex = 0;
	if ( *weapDef->flameTableFirstPerson )
		weapDef->flameTableFirstPersonPtr = BG_RegisterFlameTable( folder, weapDef->flameTableFirstPerson );
	if ( *weapDef->flameTableThirdPerson )
		weapDef->flameTableThirdPersonPtr = BG_RegisterFlameTable( folder, weapDef->flameTableThirdPerson );
	if ( I_stricmp( name, "defaultweapon" ) )
	{
		if ( !weapDef->viewLastShotEjectEffect )
			weapDef->viewLastShotEjectEffect = weapDef->viewShellEjectEffect;
		if ( !weapDef->worldLastShotEjectEffect )
			weapDef->worldLastShotEjectEffect = weapDef->worldShellEjectEffect;
		if ( !weapDef->raiseSound )
			weapDef->raiseSound = Com_FindSoundAlias( "weap_raise" );
		if ( !weapDef->putawaySound )
			weapDef->putawaySound = Com_FindSoundAlias( "weap_putaway" );
		if ( !weapDef->pickupSound )
			weapDef->pickupSound = Com_FindSoundAlias( "weap_pickup" );
		if ( !weapDef->ammoPickupSound )
			weapDef->ammoPickupSound = Com_FindSoundAlias( "weap_ammo_pickup" );
		if ( !weapDef->emptyFireSound )
			weapDef->emptyFireSound = Com_FindSoundAlias( "player_out_of_ammo" );
	}
	BG_SetupTransitionTimes( weapDef );
	BG_CheckWeaponDamageRanges( weapDef );
	if ( weapDef->enemyCrosshairRange > 15000.0f )
		Com_Error( ERR_DROP, "Enemy crosshair ranges should be less than %f ", 15000.0 );
	if ( weapDef->weapType == WEAPTYPE_PROJECTILE )
		BG_CheckProjectileValues( weapDef );
	if ( !G_ParseWeaponAccurayGraphs( weapDef ) )
		return NULL;
	I_strlwr( (char *)weapDef->szAmmoName );
	I_strlwr( (char *)weapDef->szClipName );
	return weapDef;
}

/*
=============
BG_LoadDefaultWeaponDef_LoadObj
=============
*/
WeaponDef *BG_LoadDefaultWeaponDef_LoadObj( void )
{
	InitWeaponDef( &defaultWeaponDef );
	defaultWeaponDef.szInternalName = "none";
	defaultWeaponDef.sprintDurationScale = 1.75f;
	defaultWeaponDef.accuracyGraphName[0] = "noweapon.accu";
	defaultWeaponDef.accuracyGraphName[1] = "noweapon.accu";
	G_ParseWeaponAccurayGraphs( &defaultWeaponDef );
	return &defaultWeaponDef;
}
