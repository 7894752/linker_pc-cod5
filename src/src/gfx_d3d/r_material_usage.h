/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef R_MATERIAL_USAGE_H
#define R_MATERIAL_USAGE_H

struct Material;
struct VertUsage;

struct MaterialMemoryInfo
{
	int memory;
	VertUsage *verts;
	Material *material;
};

#endif
