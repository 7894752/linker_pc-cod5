/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef DB_ASSETHEADER_H
#define DB_ASSETHEADER_H

struct XModelPieces;
struct PhysPreset;
struct PhysConstraints;
struct DestructibleDef;
struct XAnimParts;
struct XModel;
struct Material;
struct MaterialTechniqueSet;
struct GfxImage;
struct snd_alias_list_t;
struct LoadedSound;
struct clipMap_t;
struct ComWorld;
struct GameWorldSp;
struct GameWorldMp;
struct MapEnts;
struct GfxWorld;
struct GfxLightDef;
struct Font_s;
struct MenuList;
struct menuDef_t;
struct LocalizeEntry;
struct WeaponDef;
struct SndDriverGlobals;
struct FxEffectDef;
struct FxImpactTable;
struct RawFile;
struct StringTable;
struct PackIndex;

union XAssetHeader
{
	XModelPieces *xmodelPieces;
	PhysPreset *physPreset;
	PhysConstraints *physConstraints;
	DestructibleDef *destructibleDef;
	XAnimParts *parts;
	XModel *model;
	Material *material;
	MaterialTechniqueSet *techniqueSet;
	GfxImage *image;
	snd_alias_list_t *sound;
	LoadedSound *loadSnd;
	clipMap_t *clipMap;
	ComWorld *comWorld;
	GameWorldSp *gameWorldSp;
	GameWorldMp *gameWorldMp;
	MapEnts *mapEnts;
	GfxWorld *world;
	GfxLightDef *lightDef;
	Font_s *font;
	MenuList *menuList;
	menuDef_t *menu;
	LocalizeEntry *localize;
	WeaponDef *weapon;
	SndDriverGlobals *sndDriverGlobals;
	FxEffectDef *fx;
	FxImpactTable *impactFx;
	RawFile *rawfile;
	StringTable *stringTable;
	PackIndex *packIndex;
	void *data;
};

#endif
