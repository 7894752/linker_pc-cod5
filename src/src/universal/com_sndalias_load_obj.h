/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef COM_SNDALIAS_LOAD_OBJ_H
#define COM_SNDALIAS_LOAD_OBJ_H

#include "q_shared.h"
#include "com_sndalias_types.h"

#define MAX_SOUND_ALIAS_COLUMNS 256
#define MAX_SND_BUSES           64
#define MAX_SND_CURVES          32
#define MAX_SND_SPEAKERMAPS     32
#define MAX_SND_PANS            16
#define MAX_SND_PRIMED_BUFFER   0x20C00

enum snd_alias_type_t
{
	SAT_UNKNOWN = 0,
	SAT_LOADED = 1,
	SAT_STREAMED = 2,
	SAT_PRIMED = 3,
	SAT_COUNT = 4
};

enum snd_alias_field_t
{
	SA_INVALID = 0,
	SA_NAME = 1,
	SA_SEQUENCE = 2,
	SA_FILE = 3,
	SA_SUBTITLE = 4,
	SA_VOL_MIN = 5,
	SA_VOL_MAX = 6,
	SA_PITCH_MIN = 7,
	SA_PITCH_MAX = 8,
	SA_DIST_MIN = 9,
	SA_DIST_MAX = 10,
	SA_DIST_REVERB_MAX = 11,
	SA_BUS = 12,
	SA_PRIORITY = 13,
	SA_SPATIALIZED = 14,
	SA_TYPE = 15,
	SA_LOOP = 16,
	SA_PROBABILITY = 17,
	SA_LOADSPEC = 18,
	SA_MASTERSLAVE = 19,
	SA_SECONDARYALIASNAME = 20,
	SA_CHAINALIASNAME = 21,
	SA_VOLUMEFALLOFFCURVE = 22,
	SA_REVERB_FALLOFF_CURVE = 23,
	SA_VOLUME_MIN_FALLOFF_CURVE = 24,
	SA_REVERB_MIN_FALLOFF_CURVE = 25,
	SA_STARTDELAY = 26,
	SA_SPEAKERMAP = 27,
	SA_REVERB = 28,
	SA_LFEPERCENTAGE = 29,
	SA_CENTERPERCENTAGE = 30,
	SA_ENVELOP_MIN = 31,
	SA_ENVELOP_MAX = 32,
	SA_ENVELOPPERCENTAGE = 33,
	SA_REAL_DELAY = 34,
	SA_DISTANCE_LPF = 35,
	SA_MATURE = 36,
	SA_STAY_OCCLUDED = 37,
	SA_MIN_PRIORITY = 38,
	SA_MAX_PRIORITY = 39,
	SA_MIN_PRIORITY_THRESHOLD = 40,
	SA_MAX_PRIORITY_THRESHOLD = 41,
	SA_COMPRESSION = 42,
	SA_PLATFORM = 43,
	SA_CONE_INNER_ANGLE = 44,
	SA_CONE_OUTER_ANGLE = 45,
	SA_CONE_OUTER_LEVEL = 46,
	SA_CYL_INNER_RADIUS = 47,
	SA_CYL_OUTER_RADIUS = 48,
	SA_CYL_OUTER_LEVEL = 49,
	SA_REVERB_SEND = 50,
	SA_LIMIT_COUNT = 51,
	SA_LIMIT_TYPE = 52,
	SA_ENTITY_LIMIT_COUNT = 53,
	SA_ENTITY_LIMIT_TYPE = 54,
	SA_TEAM_VOL_MOD = 55,
	SA_TEAM_PITCH_MOD = 56,
	SA_RANDOMIZE_TYPE = 57,
	SA_OCCLUSION_LEVEL = 58,
	SA_OCCLUSION_WET_DRY = 59,
	SA_MOVE_TYPE = 60,
	SA_MOVE_TIME = 61,
	SA_DOPPLER = 62,
	SA_ISBIG = 63,
	SA_NUMFIELDS = 64
};


void Com_InitSoundAlias( void );
void Com_LoadSoundAliasFile( const char *loadSpec, const char *loadSpecCurGame, const char *sourceFile );
void Com_MakeSoundAliasesPermanent( snd_alias_list_t *aliasList, SndAliasFileList *fileList );
int Com_LoadSoundAliasSounds( SndAliasFileList *fileList );
void Save_snd_alias_list_nameCustom( snd_alias_list_name *var, snd_alias_list_name *out );
void Mark_snd_alias_list_nameCustom( snd_alias_list_name *var );

#endif
