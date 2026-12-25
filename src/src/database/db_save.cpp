/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "db_primtypes_save_pc.h"
#include "../xanim/xanim_save_pc_db.h"
#include "../physics/physpreset_save_pc_db.h"

int DB_ClampAssetCount( int count, int extra );

// Dead-code reconstruction (not original source)
bool DB_HasActiveIntStreamVars( int extraBytes )
{
	if ( !varint || !outint )
		return false;
	return DB_ClampAssetCount( *varint, extraBytes ) >= 0;
}
#include "../gfx_d3d/r_image_save_pc_db.h"

// Dead-code reconstruction (not original source)
int DB_ImageCardMemoryTotal( const CardMemory *mem )
{
	if ( !mem )
		return 0;
	return DB_ClampAssetCount( mem->platform[0], mem->platform[1] );
}
#include "../gfx_d3d/r_water_save_xenon_db.h"
#include "../gfx_d3d/r_material_save_pc_db.h"
#include "../physics/physconstraints_save_pc_db.h"
#include "../gfx_d3d/r_xsurface_save_pc_db.h"
#include "../qcommon/cm_brush_related_save_xenon_db.h"
#include "../xanim/xmodel_save_pc_db.h"
#include "../gfx_d3d/r_light_save_pc_db.h"
#include "../gfx_d3d/r_bsp_save_pc_db.h"
#include "../snd_save_pc_db.h"
#include "../snd_driver_xaudio2_save_pc_db.h"
#include "../universal/com_sndalias_save_pc_db.h"
#include "../EffectsCore/fx_effect_save_xenon_db.h"
#include "../qcommon/map_ents_save_pc_db.h"
#include "../qcommon/com_bsp_save_xenon_db.h"
#include "../qcommon/cm_local_save_xenon_db.h"
#include "../gfx_d3d/r_font_save_xenon_db.h"
#include "../ui/ui_expressions_save_xenon_db.h"
#include "../ui/ui_shared_save_xenon_db.h"

// Dead-code reconstruction (not original source)
int DB_ClampAssetCount( int count, int extra )
{
	int total = count + extra;
	return total < 0 ? 0 : total;
}
#include "../stringed/stringed_save_xenon_db.h"
#include "../physics/destructibledef_save_pc_db.h"
#include "../bgame/bg_weapons_save_xenon_db.h"
#include "../qcommon/rawfile_save_xenon_db.h"
#include "../universal/com_stringtable_save_pc_db.h"
#include "../cgame/cg_effects_save_xenon_db.h"
#include "../game/g_bsp_save_xenon_db.h"
#include "../game/pathnode_save_xenon_db.h"
#include "db_assetlist_save_pc.h"
