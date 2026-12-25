/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef PHYSPRESET_H
#define PHYSPRESET_H

struct PhysMass
{
	float centerOfMass[3];
};

struct PhysPreset
{
	const char *name;
	int type;
	float mass;
	float bounce;
	float friction;
	float bulletForceScale;
	float explosiveForceScale;
	const char *sndAliasPrefix;
	float piecesSpreadFraction;
	float piecesUpwardVelocity;
	int canFloat;
	float gravityScale;
};

#endif
