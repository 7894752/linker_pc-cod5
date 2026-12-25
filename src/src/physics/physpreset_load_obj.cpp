/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <stddef.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/com_math_inlines.h"
#include "../universal/com_memory_inlines.h"
#include "../universal/com_files.h"
#include "../../common/cmdlib.h"


#include "physpreset.h"

typedef void *(*PhysPresetAllocator)(int size);


struct PhysPresetInfo
{
	float mass;
	float bounce;
	float friction;
	int isFrictionInfinity;
	float bulletForceScale;
	float explosiveForceScale;
	const char *sndAliasPrefix;
	float piecesSpreadFraction;
	float piecesUpwardVelocity;
	int canFloat;
	float gravityScale;
};

PhysPresetAllocator physAlloc;
int marker_physpreset_load_obj;

#define PHYSPRESET_MAX_FILE_BUFFER 8192

cspField_t physPresetFields[] =
	{
		{"mass", offsetof(PhysPresetInfo, mass), CSPFT_FLOAT},
		{"bounce", offsetof(PhysPresetInfo, bounce), CSPFT_FLOAT},
		{"friction", offsetof(PhysPresetInfo, friction), CSPFT_FLOAT},
		{"isFrictionInfinity", offsetof(PhysPresetInfo, isFrictionInfinity), CSPFT_QBOOLEAN},
		{"bulletForceScale", offsetof(PhysPresetInfo, bulletForceScale), CSPFT_FLOAT},
		{"explosiveForceScale", offsetof(PhysPresetInfo, explosiveForceScale), CSPFT_FLOAT},
		{"sndAliasPrefix", offsetof(PhysPresetInfo, sndAliasPrefix), CSPFT_STRING},
		{"piecesSpreadFraction", offsetof(PhysPresetInfo, piecesSpreadFraction), CSPFT_FLOAT},
		{"piecesUpwardVelocity", offsetof(PhysPresetInfo, piecesUpwardVelocity), CSPFT_FLOAT},
		{"canFloat", offsetof(PhysPresetInfo, canFloat), CSPFT_INT},
		{"gravityScale", offsetof(PhysPresetInfo, gravityScale), CSPFT_FLOAT}};

/*
=============
PhysPreset_Alloc
=============
*/
inline void *PhysPreset_Alloc(int size)
{
	return physAlloc(size);
}

/*
=============
PhysPreset_Strcpy
=============
*/
static void PhysPreset_Strcpy(unsigned char *member, const char *keyValue)
{
	if (!*keyValue)
	{
		*(const char **)member = "";
		return;
	}

	char *buffer = (char *)(PhysPreset_Alloc((int)(strlen(keyValue) + 1)));
	strcpy(buffer, keyValue);
	*(const char **)member = buffer;
}

/*
=============
PhysPresetLoadFile
=============
*/
PhysPreset *PhysPresetLoadFile(const char *name, PhysPresetAllocator alloc)
{
	char path[64];
	unsigned char buffer[PHYSPRESET_MAX_FILE_BUFFER];
	PhysPresetInfo parsed;
	int file;
	const char *magic = "PHYSIC";
	int magicLength = (int)strlen(magic);

	if (!strlen(name))
		return 0;
	if (Com_sprintf(path, sizeof(path), "physic/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_PHYS, "ERROR: filename '%s' too long\n", path);
		return 0;
	}

	int fileLength = FS_FOpenFileByMode(path, &file, FS_READ);
	if (fileLength < 0)
	{
		Com_PrintError(CON_CHANNEL_PHYS, "ERROR: physics preset '%s' not found\n", name);
		return 0;
	}
	FS_Read(buffer, magicLength, file);
	buffer[magicLength] = 0;
	if (strncmp((const char *)buffer, magic, magicLength))
	{
		Com_PrintError(CON_CHANNEL_PHYS, "ERROR: file [%s] is not a physics preset file\n", name);
		FS_FCloseFile(file);
		return 0;
	}
	if (fileLength - magicLength >= (int)sizeof(buffer))
	{
		Com_PrintError(CON_CHANNEL_PHYS, "ERROR: physics preset file [%s] is to big\n", name);
		FS_FCloseFile(file);
		return 0;
	}
	FS_Read(buffer, fileLength - magicLength, file);
	buffer[fileLength - magicLength] = 0;
	FS_FCloseFile(file);
	if (!Info_Validate((const char *)buffer))
	{
		Com_PrintError(CON_CHANNEL_PHYS, "ERROR: physics preset file [%s] is not valid\n", name);
		return 0;
	}

	memset(&parsed, 0, sizeof(parsed));
	parsed.gravityScale = 1.0f;
	parsed.sndAliasPrefix = "";
	physAlloc = alloc;
	if (!ParseConfigStringToStruct(
	        (unsigned char *)(&parsed), physPresetFields, ARRAY_COUNT( physPresetFields ),
	        (const char *)buffer, 0, 0, PhysPreset_Strcpy))
		return 0;

	PhysPreset *preset = (PhysPreset *)alloc(sizeof(PhysPreset));
	parsed.mass = I_fclamp(parsed.mass, 1.0f, 2000.0f);
	parsed.gravityScale = I_fclamp(parsed.gravityScale, 0.01f, 10.0f);
	preset->mass = parsed.mass * 0.001f;
	preset->bounce = parsed.bounce;
	preset->friction = parsed.isFrictionInfinity ? 1.0e10f : parsed.friction;
	preset->bulletForceScale = parsed.bulletForceScale;
	preset->explosiveForceScale = parsed.explosiveForceScale;
	preset->sndAliasPrefix = parsed.sndAliasPrefix;
	preset->piecesSpreadFraction = parsed.piecesSpreadFraction;
	preset->piecesUpwardVelocity = parsed.piecesUpwardVelocity;
	preset->canFloat = parsed.canFloat;
	preset->gravityScale = parsed.gravityScale;
	return preset;
}
