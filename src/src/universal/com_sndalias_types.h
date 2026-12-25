/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef COM_SNDALIAS_TYPES_H
#define COM_SNDALIAS_TYPES_H

struct XA2Sound
{
	unsigned char *data;
	unsigned int size;
};

struct LoadedSound
{
	const char *name;
	XA2Sound sound;
};

struct PrimedSound
{
	const char *name;
	unsigned char *buffer;
	unsigned int size;
};

struct StreamFileName
{
	unsigned int fileIndex;
	const char *dir;
	const char *name;
};

struct StreamedSound
{
	StreamFileName filename;
	PrimedSound *primed;
};

union SoundFileRef
{
	LoadedSound *loadSnd;
	StreamedSound streamSnd;
};

struct SoundFile
{
	unsigned char type;
	unsigned char exists;
	SoundFileRef u;
};

struct SndCurveData
{
	char name[32];
	int knotCount;
	float knots[8][2];
};

struct SndGlobalFloatTable
{
	char name[32];
	float values[12];
};

struct SndGlobalIntTable
{
	char name[32];
	float primaryValue;
	int values[7];
};

struct SndGlobalChannelMap
{
	int inputChannelCount;
	int outputChannelCount;
	float matrix[16];
};

struct SndGlobalSpeakerMap
{
	char name[32];
	SndGlobalChannelMap channelMaps[2][2];
};

struct SndGlobalPan
{
	char name[32];
	float levels[6];
};

struct SndDriverGlobals
{
	const char *name;
	SndGlobalFloatTable volumes[64];
	SndGlobalIntTable groups[64];
	SndCurveData curves[32];
	SndGlobalSpeakerMap speakerMaps[32];
	SndGlobalPan pans[16];
};

enum SndCurveType
{
	SND_CURVE_DEFAULT = 0,
};

enum SndPanType
{
	SND_PAN_DEFAULT = 0,
};

struct snd_alias_t
{
	const char *aliasName;
	int id;
	const char *subtitle;
	const char *secondaryAliasName;
	const char *chainAliasName;
	SoundFile *soundFile;
	int sequence;
	float volMin;
	float volMax;
	float pitchMin;
	float pitchMax;
	float distMin;
	float distMax;
	float distReverbMax;
	float slavePercentage;
	float probability;
	float lfePercentage;
	float centerPercentage;
	float envelopMin;
	float envelopMax;
	float envelopPercentage;
	float minPriority;
	float maxPriority;
	float minPriorityThreshold;
	float maxPriorityThreshold;
	float reverbSend;
	float teamVolMod;
	float teamPitchMod;
	float occlusionLevel;
	float occlusionWetDry;
	float moveTime;
	int startDelay;
	int speakerMap;
	int flags;
	int volumeFalloffCurve;
	int reverbFalloffCurve;
	int volumeMinFalloffCurve;
	int reverbMinFalloffCurve;
	int limitCount;
	int limitType;
	int entityLimitCount;
	int entityLimitType;
	int randomizeType;
	float cylInnerRadius;
	float cylOuterRadius;
	float cylOuterLevel;
};

struct snd_alias_list_t
{
	const char *aliasName;
	snd_alias_t *head;
	int count;
};

typedef snd_alias_list_t *snd_alias_list_name;

struct SoundFile;

struct SndAliasFileList
{
	int count;
	SoundFile *files;
};

#endif
