/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../../common/brush_edges.h"
#include "xmodel.h"
#include "../../common/cmdlib.h"

void SnapPointToIntersectingPlanes(const float *plane[3], float xyz[3], float snapGrid, float snapEpsilon);
bool BuildAdjacencyWindings(const float (*planes)[4], unsigned int planeCount, const SimplePlaneIntersection *points, unsigned int pointCount, adjacencyWinding_t *windings);

#include "xmodel_phys.h"

#define PHYS_GEOM_NONE 0
#define PHYS_GEOM_BOX 1
#define PHYS_GEOM_BRUSHMODEL 2
#define PHYS_GEOM_BRUSH 3
#define PHYS_GEOM_CYLINDER 4
#define PHYS_GEOM_CAPSULE 5

#define XMODEL_PHYS_COLL_MAP_VERSION 4
#define MAX_BUILD_SIDES 32
#define PHYS_MAX_INTERSECTION_PTS 1024
#define PHYS_BRUSH_AXIAL_SIDES 6
#define PHYS_MAX_SIDE_ADJACENT 12

int VecNCompareCustomEpsilon(const float *v0, const float *v1, float epsilon, int len);
float Q_rint(float in);

/*
=============
Map_SkipOptionalArg
=============
*/
static void Map_SkipOptionalArg(const char **parse, const char *argName)
{
	const char *token = Com_Parse(parse);
	if (strcmp(token, argName))
		Com_UngetToken();
	else
		Com_ParseOnLine(parse);
}

extern "C" int FS_ReadFile(const char *qpath, void **buffer);
extern "C" void FS_FreeFile(void *buffer);

/*
=============
XModel_CountPhysicsGeomsByType
=============
*/
// Dead-code reconstruction (not original source)
unsigned int XModel_CountPhysicsGeomsByType( const PhysGeomList *geomList, int geomType )
{
	unsigned int i;
	unsigned int matches;

	if ( !geomList || !geomList->geoms )
		return 0;
	matches = 0;
	for ( i = 0; i < geomList->count; i++ )
	{
		if ( geomList->geoms[i].type == geomType )
			matches++;
	}
	return matches;
}

static bool PlaneEqual(const float *p1, const float *p2)
{
	if (!VecNCompareCustomEpsilon(p1, p2, 0.001f, 3))
		return false;
	if ((float)fabs(p1[3] - p2[3]) >= 0.001)
		return false;
	return true;
}

/*
=============
RemoveDuplicateBrushPlanes
=============
*/
bool RemoveDuplicateBrushPlanes(
	float planes[][4],
	unsigned int *sideCount,
	const char *filename,
	unsigned int geomIndex)
{
	float negatedNormal[3];
	for (unsigned int sideIndex = 1; sideIndex < *sideCount; ++sideIndex)
	{
		float lenErr = (float)(Vec3LengthSq(planes[sideIndex]) - 1.0);
		if (!(fabs(lenErr) < 0.002f))
		{
			Com_PrintWarning(CON_CHANNEL_ANIM, "Collmap for %s, Brush %i: degenerate plane\n", filename, geomIndex);
			for (unsigned int next = sideIndex + 1; next < *sideCount; ++next)
			{
				Vec4Copy(planes[next], planes[next - 1]);
			}
			--*sideCount;
			--sideIndex;
			continue;
		}
		for (unsigned int previous = 0; previous < sideIndex; ++previous)
		{
			if (PlaneEqual(planes[sideIndex], planes[previous]))
			{
				for (unsigned int next = sideIndex + 1; next < *sideCount; ++next)
				{
					Vec4Copy(planes[next], planes[next - 1]);
				}
				--*sideCount;
				--sideIndex;
				break;
			}
			negatedNormal[0] = -planes[previous][0];
			negatedNormal[1] = -planes[previous][1];
			negatedNormal[2] = -planes[previous][2];
			if (VecNCompareCustomEpsilon(planes[sideIndex], negatedNormal, 0.001f, 3) && planes[sideIndex][3] <= -planes[previous][3])
			{
				Com_PrintWarning(CON_CHANNEL_ANIM, "Map %s, Brush %i: mirrored plane\n", filename, geomIndex);
				return false;
			}
		}
	}
	return true;
}

/*
=============
AddBrushBevels
=============
*/
static bool AddBrushBevels(
	const float *maxs,
	float (*planes)[4],
	adjacencyWinding_t *windings,
	unsigned int *sideCount,
	unsigned int maxSideCount,
	const float *mins,
	const char *filename,
	unsigned int geomIndex)
{
	unsigned int axis;
	int dir;
	unsigned int order;
	unsigned int side;
	float planeTemp[4];
	adjacencyWinding_t tempWinding;

	order = 0;
	for (axis = 0; axis < 3; ++axis)
	{
		for (dir = -1; dir <= 1; dir += 2, ++order)
		{
			for (side = 0; side < *sideCount && planes[side][axis] != (float)dir; ++side)
				;
			if (side == *sideCount)
			{
				if (*sideCount == maxSideCount)
				{
					Com_PrintError(CON_CHANNEL_ANIM, "ERROR: MAX_BUILD_SIDES for physics collmap %s, Brush %i\n", filename, geomIndex);
					return false;
				}
				memset(planes[*sideCount], 0, sizeof(planes[*sideCount]));
				planes[*sideCount][axis] = (float)dir;
				if (dir == 1)
					planes[*sideCount][3] = maxs[axis];
				else
					planes[*sideCount][3] = -mins[axis];
				windings[(*sideCount)++].numsides = 0;
			}
			if (side != order)
			{
				Vec4Copy(planes[order], planeTemp);
				Vec4Copy(planes[side], planes[order]);
				Vec4Copy(planeTemp, planes[side]);
				memcpy(&tempWinding, &windings[order], sizeof(tempWinding));
				memcpy(&windings[order], &windings[side], sizeof(tempWinding));
				memcpy(&windings[side], &tempWinding, sizeof(tempWinding));
			}
		}
	}
	return true;
}

/*
=============
SnapAxialVector
=============
*/
static bool SnapAxialVector(float normal[3])
{
	for (int axis = 0; axis < 3; ++axis)
	{
		if (fabs(normal[axis] - 1.0f) < 0.0000001)
		{
			Vec3Set(normal, 0.0f, 0.0f, 0.0f);
			normal[axis] = 1.0f;
			return true;
		}
		if (fabs(normal[axis] - -1.0f) < 0.0000001)
		{
			Vec3Set(normal, 0.0f, 0.0f, 0.0f);
			normal[axis] = -1.0f;
			return true;
		}
	}
	return false;
}

/*
=============
SnapPlane
=============
*/
void SnapPlane(float plane[])
{
	SnapAxialVector(plane);
	if (fabs(plane[3] - Q_rint(plane[3])) < 0.001)
		plane[3] = Q_rint(plane[3]);
}

/*
=============
AddSimplePoint
=============
*/
static int AddSimplePoint(
	const float (*planes)[4],
	unsigned int planeCount,
	const unsigned int *planeIndex,
	const float *xyz,
	SimplePlaneIntersection *points,
	int pointCount,
	int maxPointCount)
{
	for (unsigned int sideIndex = 0; sideIndex < planeCount; ++sideIndex)
	{
		if (sideIndex == planeIndex[0] || sideIndex == planeIndex[1] || sideIndex == planeIndex[2])
			continue;
		const float distance = Vec3Dot(planes[sideIndex], xyz) - planes[sideIndex][3];
		if (distance > 0.01f)
			return pointCount;
	}
	if (pointCount >= maxPointCount)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "More than %i points from plane intersections on %i-sided brush.  Simplify the collision geometry.\n",
		               pointCount,
		               planeCount);
		return 0;
	}
	Vec3Copy(xyz, points[pointCount].xyz);
	points[pointCount].planeIndex[0] = planeIndex[0];
	points[pointCount].planeIndex[1] = planeIndex[1];
	points[pointCount].planeIndex[2] = planeIndex[2];
	return pointCount + 1;
}

/*
=============
GetPlaneIntersections
=============
*/
static unsigned int GetPlaneIntersections(
	const float (*planes)[4],
	unsigned int planeCount,
	SimplePlaneIntersection *points,
	int maxPointCount)
{
	const float *plane[3];
	float xyz[3];
	unsigned int planeIndex[3];
	unsigned int idx[3];
	int pointCount = 0;
	for (idx[0] = 0; idx[0] < planeCount - 2; ++idx[0])
	{
		planeIndex[0] = idx[0];
		plane[0] = planes[idx[0]];
		for (idx[1] = idx[0] + 1; idx[1] < planeCount - 1; ++idx[1])
		{
			planeIndex[1] = idx[1];
			plane[1] = planes[idx[1]];
			for (idx[2] = idx[1] + 1; idx[2] < planeCount; ++idx[2])
			{
				planeIndex[2] = idx[2];
				plane[2] = planes[idx[2]];
				if (IntersectPlanes(plane, xyz))
				{
					SnapPointToIntersectingPlanes(
					    plane, xyz, 0.25f, 0.01f);
					pointCount = AddSimplePoint(
					    planes, planeCount, planeIndex, xyz,
					    points, pointCount, maxPointCount);
				}
			}
		}
	}
	return (unsigned int)pointCount;
}

/*
=============
Map_SkipNamedFlags
=============
*/
static bool Map_SkipNamedFlags(const char **parse, const char *key)
{
	const char *tokenText = Com_Parse(parse);
	if (strcmp(tokenText, key))
	{
		Com_UngetToken();
		return true;
	}
	for (;;)
	{
		const char *token = Com_ParseOnLine(parse);
		if (!token[0])
		{
			Com_PrintError(CON_CHANNEL_ANIM, "missing token for '%s' on collmap\n", key);
			return false;
		}
		if (token[0] == ';' || token[strlen(token) - 1] == ';')
			break;
	}
	return true;
}

/*
=============
XModel_ParsePhysicsBrushGeom
=============
*/
static bool XModel_ParsePhysicsBrushGeom(
	const char **parse,
	const char *filename,
	int geom_index,
	PhysGeomInfo *geom,
	void *(*alloc)(int))
{
	float points[3][3];
	float plane[MAX_BUILD_SIDES][4];
	SimplePlaneIntersection intersectionPoints[1024];
	adjacencyWinding_t windings[MAX_BUILD_SIDES];
	float mins[3];
	float maxs[3];
	unsigned int sideCount;
	unsigned int pointCount;
	unsigned int edgeIndex;
	unsigned int sideIndex;
	unsigned int axis;
	unsigned int dir;
	unsigned int order;
	unsigned int ptIndex;

	sideCount = 0;
	Map_SkipOptionalArg(parse, "layer");
	if (!Map_SkipNamedFlags(parse, "contents"))
		return false;
	if (!Map_SkipNamedFlags(parse, "toolFlags"))
		return false;

	while (true)
	{
		const char *token = Com_Parse(parse);
		if (!token[0])
			return false;
		if (!strcmp(token, "}"))
			break;

		Com_UngetToken();
		if (sideCount == MAX_BUILD_SIDES)
		{
			Com_PrintError(CON_CHANNEL_ANIM, "ERROR: MAX_BUILD_SIDES (%i) -- brush too many sides.  Simplify the collision geometry.",
			               MAX_BUILD_SIDES);
			return false;
		}

		Com_Parse1DMatrix(parse, 3, points[0]);
		Com_Parse1DMatrix(parse, 3, points[1]);
		Com_Parse1DMatrix(parse, 3, points[2]);
		PlaneFromPoints(plane[sideCount], points[0], points[1], points[2]);
		SnapPlane(plane[sideCount]);
		++sideCount;
		Com_SkipRestOfLine(parse);
	}

	if (!RemoveDuplicateBrushPlanes(plane, &sideCount, filename, geom_index))
		return false;
	if (!sideCount)
		return false;

	pointCount = GetPlaneIntersections(plane, sideCount, intersectionPoints, 1024);
	Vec3Copy(intersectionPoints[0].xyz, mins);
	Vec3Copy(intersectionPoints[0].xyz, maxs);
	for (ptIndex = 1; ptIndex < pointCount; ++ptIndex)
	{
		for (axis = 0; axis < 3; ++axis)
		{
			if (intersectionPoints[ptIndex].xyz[axis] < mins[axis])
				mins[axis] = intersectionPoints[ptIndex].xyz[axis];
			else if (intersectionPoints[ptIndex].xyz[axis] > maxs[axis])
				maxs[axis] = intersectionPoints[ptIndex].xyz[axis];
		}
	}

	if (!AddBrushBevels(
	        maxs,
	        plane,
	        windings,
	        &sideCount,
	        MAX_BUILD_SIDES,
	        mins,
	        filename,
	        geom_index))
		return false;

	pointCount = GetPlaneIntersections(plane, sideCount, intersectionPoints, 1024);
	edgeIndex = 0;
	for (sideIndex = 0; sideIndex < sideCount; ++sideIndex)
	{
		if (BuildBrushdAdjacencyWindingForSide(
		        filename,
		        plane[sideIndex],
		        (int)sideIndex,
		        intersectionPoints,
		        (int)pointCount,
		        &windings[sideIndex],
		        sizeof(windings[sideIndex].sides) / sizeof(windings[sideIndex].sides[0])))
		{
			edgeIndex += (unsigned int)windings[sideIndex].numsides;
		}
		else
		{
			windings[sideIndex].numsides = 0;
		}
	}

	if (!edgeIndex)
		return false;

	geom->brush = (BrushWrapper *)alloc(sizeof(BrushWrapper));
	memset(geom->brush, 0, sizeof(BrushWrapper));
	Vec3Copy(mins, geom->brush->mins);
	Vec3Copy(maxs, geom->brush->maxs);
	geom->brush->totalEdgeCount = (int)edgeIndex;
	geom->brush->baseAdjacentSide = (unsigned char *)alloc((int)edgeIndex);

	edgeIndex = 0;
	order = 0;
	for (axis = 0; axis < 3; ++axis)
	{
		for (dir = 0; dir < 2; ++dir, ++order)
		{
			adjacencyWinding_t *winding = &windings[order];
			geom->brush->edgeCount[dir][axis] =
			    (unsigned char)winding->numsides;
			geom->brush->firstAdjacentSideOffsets[dir][axis] =
			    (unsigned short)edgeIndex;
			for (ptIndex = 0; ptIndex < (unsigned int)winding->numsides; ++ptIndex)
			{
				geom->brush->baseAdjacentSide[edgeIndex + ptIndex] =
				    (unsigned char)winding->sides[ptIndex];
			}
			edgeIndex += (unsigned int)winding->numsides;
		}
	}

	geom->brush->numsides = sideCount - PHYS_BRUSH_AXIAL_SIDES;
	if (geom->brush->numsides)
	{
		geom->brush->sides = (cbrushside_t *)alloc(sizeof(cbrushside_t) * geom->brush->numsides);
		geom->brush->planes = (cplane_s *)alloc(sizeof(cplane_s) * geom->brush->numsides);
		for (sideIndex = 0; sideIndex < geom->brush->numsides; ++sideIndex, ++order)
		{
			geom->brush->sides[sideIndex].edgeCount = (unsigned char)windings[order].numsides;
			geom->brush->sides[sideIndex].firstAdjacentSideOffset = (unsigned short)edgeIndex;
			for (ptIndex = 0; ptIndex < (unsigned int)windings[order].numsides; ++ptIndex)
			{
				geom->brush->baseAdjacentSide[edgeIndex + ptIndex] =
				    (unsigned char)windings[order].sides[ptIndex];
			}
			edgeIndex += (unsigned int)windings[order].numsides;
			Vec3Copy(plane[order], geom->brush->planes[sideIndex].normal);
			geom->brush->planes[sideIndex].dist = plane[order][3];
			geom->brush->sides[sideIndex].plane = &geom->brush->planes[sideIndex];
		}
	}

	geom->brush->numverts = pointCount;
	geom->brush->verts = (float (*)[3])alloc(sizeof(float[3]) * geom->brush->numverts);
	for (ptIndex = 0; ptIndex < geom->brush->numverts; ++ptIndex)
		Vec3Copy(intersectionPoints[ptIndex].xyz, geom->brush->verts[ptIndex]);
	return true;
}

/*
=============
XModel_ParsePhysicsBoxGeom
=============
*/
static bool XModel_ParsePhysicsBoxGeom(
	PhysGeomInfo *geom,
	const char **parse)
{
	if (Com_Parse(parse)[0] != '{')
	{
		Com_PrintError(CON_CHANNEL_ANIM, "Expecting '{' while parsing physics cylinder");
		return false;
	}
	geom->type = PHYS_GEOM_BOX;
	geom->orientation[0][0] = Com_ParseFloat(parse);
	geom->orientation[0][1] = Com_ParseFloatOnLine(parse);
	geom->orientation[0][2] = Com_ParseFloatOnLine(parse);
	geom->orientation[1][0] = Com_ParseFloat(parse);
	geom->orientation[1][1] = Com_ParseFloatOnLine(parse);
	geom->orientation[1][2] = Com_ParseFloatOnLine(parse);
	geom->orientation[2][0] = Com_ParseFloat(parse);
	geom->orientation[2][1] = Com_ParseFloatOnLine(parse);
	geom->orientation[2][2] = Com_ParseFloatOnLine(parse);
	geom->offset[0] = Com_ParseFloatOnLine(parse);
	geom->offset[1] = Com_ParseFloatOnLine(parse);
	geom->offset[2] = Com_ParseFloatOnLine(parse);
	geom->halfLengths[0] = Com_ParseFloatOnLine(parse);
	geom->halfLengths[1] = Com_ParseFloatOnLine(parse);
	geom->halfLengths[2] = Com_ParseFloatOnLine(parse);
	if (!Com_MatchToken(parse, "}", 0))
		return false;
	return true;
}

/*
=============
XModel_ParsePhysicsCylinderGeom
=============
*/
static char XModel_ParsePhysicsCylinderGeom(
	const char **parse,
	PhysGeomInfo *geom)
{
	float axis[3];
	float angles[3];

	if (Com_Parse(parse)[0] != '{')
	{
		Com_PrintError(CON_CHANNEL_ANIM, "Expecting '{' while parsing physics cylinder");
		return false;
	}
	geom->type = PHYS_GEOM_CYLINDER;
	axis[0] = Com_ParseFloat(parse);
	axis[1] = Com_ParseFloatOnLine(parse);
	axis[2] = Com_ParseFloatOnLine(parse);
	geom->offset[0] = Com_ParseFloatOnLine(parse);
	geom->offset[1] = Com_ParseFloatOnLine(parse);
	geom->offset[2] = Com_ParseFloatOnLine(parse);
	geom->halfLengths[0] = Com_ParseFloatOnLine(parse) * 0.5;
	geom->halfLengths[1] = Com_ParseFloatOnLine(parse);
	if (!Com_MatchToken(parse, "}", 0))
		return false;
	vectoangles(axis, angles);
	AnglesToAxis(angles, geom->orientation);
	return true;
}

/*
=============
SkipEpair
=============
*/
bool SkipEpair(const char *token, const char **parse)
{
	const char *value;

	if (token[strlen(token) - 2] == '\\')
	{
		Com_PrintError(CON_CHANNEL_ANIM, "SkipEpair: key '%s' ends with a '\\'\n", token);
		return false;
	}
	if (strchr(token, '\n') || strchr(token, '\r'))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "SkipEpair: key '%s' contains a newline character\n", token);
		return false;
	}
	if (strchr(token, '"'))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "SkipEpair: key '%s' contains a \" character, will cause parsing errors\n", token);
		return false;
	}

	value = Com_ParseOnLine(parse);
	if (value[strlen(value) - 2] == '\\')
	{
		Com_PrintError(CON_CHANNEL_ANIM, "SkipEpair: value '%s' ends with a '\\'\n", value);
		return false;
	}
	if (strchr(value, '\n') || strchr(value, '\r'))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "SkipEpair: value '%s' contains a newline character (use of '\\' at end of value?)\n",
		               value);
		return false;
	}
	if (strchr(value, '"'))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "SkipEpair: value '%s' contains a \" character, will cause parsing errors\n",
		               value);
		return false;
	}
	return true;
}

/*
=============
XModel_CalcPhysicsGeomBounds
=============
*/
static void XModel_CalcPhysicsGeomBounds(
	const PhysGeomInfo *geom,
	float *out_mins,
	float *out_maxs)
{
	float radius;
	float extent[3];
	unsigned int axisIndex;

	if (geom->brush)
	{
		Vec3Copy(geom->brush->mins, out_mins);
		Vec3Copy(geom->brush->maxs, out_maxs);
		return;
	}

	Vec3Set(extent, 0.0f, 0.0f, 0.0f);
	switch (geom->type)
	{
	case PHYS_GEOM_BOX:
		Vec3Copy(geom->halfLengths, extent);
		break;
	case PHYS_GEOM_CYLINDER:
		extent[0] = geom->halfLengths[0];
		extent[1] = geom->halfLengths[1];
		extent[2] = geom->halfLengths[1];
		break;
	}

	for (axisIndex = 0; axisIndex < 3; ++axisIndex)
	{
		radius = fabs(geom->orientation[1][axisIndex] * extent[1]) + fabs(geom->orientation[0][axisIndex] * extent[0]) + fabs(geom->orientation[2][axisIndex] * extent[2]);
		out_mins[axisIndex] = geom->offset[axisIndex] - radius;
		out_maxs[axisIndex] = radius + geom->offset[axisIndex];
	}
}

/*
=============
Xmodel_CountPhysicsCollMapGeoms
=============
*/
static unsigned int Xmodel_CountPhysicsCollMapGeoms(
	const char **parse,
	const char *filename)
{
	const char *token;
	unsigned int geomCount;

	token = Com_Parse(parse);
	if (strcmp(token, "iwmap"))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: '%s' is missing 'iwmap' version specification\n",
		               filename);
		return 0;
	}

	token = Com_Parse(parse);
	if (atoi(token) != XMODEL_PHYS_COLL_MAP_VERSION)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: '%s' is version '%s'; should be version '%i'\n",
		               filename,
		               token,
		               XMODEL_PHYS_COLL_MAP_VERSION);
		return 0;
	}

	while (true)
	{
		token = Com_Parse(parse);
		if (!token[0])
			return 0;
		if (!strcmp(token, "{"))
			break;
		Com_SkipRestOfLine(parse);
	}

	if (strcmp(token, "{"))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: ParsePhysicsCollMap: { not found, found %s on line %d",
		               token,
		               Com_GetCurrentParseLine());
		return 0;
	}

	geomCount = 0;
	while (true)
	{
		token = Com_Parse(parse);
		if (!token[0])
		{
			Com_PrintError(CON_CHANNEL_ANIM, "ERROR: ParsePhysicsCollMap: EOF without closing brace");
			return 0;
		}
		if (!strcmp(token, "}"))
			return geomCount;

		if (!strcmp(token, "{"))
		{
			token = Com_Parse(parse);
			if (!token[0])
				return geomCount;
			if (!strcmp(token, "curve"))
			{
				Com_PrintError(CON_CHANNEL_ANIM, "ERROR: cannot have curves in collision maps");
				return 0;
			}
			if (!strcmp(token, "mesh"))
			{
				Com_PrintError(CON_CHANNEL_ANIM, "ERROR: cannot have patch terrain in collision maps");
				return 0;
			}

			if (!strcmp(token, "physics_cylinder"))
			{
				if (Com_SkipBracedSection(parse, 0, 1) || !Com_MatchToken(parse, "}", 1))
					return 0;
				++geomCount;
			}
			else if (!strcmp(token, "physics_box"))
			{
				if (Com_SkipBracedSection(parse, 0, 1) || !Com_MatchToken(parse, "}", 1))
					return 0;
				++geomCount;
			}
			else
			{
				Com_UngetToken();
				if (Com_SkipBracedSection(parse, 1, 1))
					return 0;
				++geomCount;
			}
		}
		else if (!SkipEpair(token, parse))
		{
			return 0;
		}
	}
}

/*
=============
XModel_ParsePhysicsCollMap
=============
*/
static PhysGeomList *XModel_ParsePhysicsCollMap(
	const char **parse,
	const char *filename,
	unsigned int geom_count,
	void *(*alloc)(int))
{
	unsigned int geomIndex;
	const char *token;
	PhysGeomList *geomList;

	token = Com_Parse(parse);
	if (strcmp(token, "iwmap"))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: '%s' is missing 'iwmap' version specification\n",
		               filename);
		return 0;
	}
	token = Com_Parse(parse);
	if (atoi(token) != 4)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: '%s' is version '%s'; should be version '%i'\n",
		               filename,
		               token,
		               4);
		return 0;
	}
	while (true)
	{
		token = Com_Parse(parse);
		if (!token[0])
			return 0;
		if (!strcmp(token, "{"))
			break;
		Com_SkipRestOfLine(parse);
	}
	if (strcmp(token, "{"))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: ParsePhysicsCollMap: { not found, found %s on line %d",
		               token,
		               Com_GetCurrentParseLine());
		return 0;
	}

	geomList = (PhysGeomList *)alloc(
	    (int)sizeof(PhysGeomList));
	memset(geomList, 0, sizeof(*geomList));
	geomList->count = geom_count;
	geomList->geoms = (PhysGeomInfo *)alloc(
	    sizeof(PhysGeomInfo) * geom_count);
	memset(geomList->geoms, 0, sizeof(PhysGeomInfo) * geom_count);

	geomIndex = 0;
	while (geomIndex < geom_count)
	{
		token = Com_Parse(parse);
		if (!token[0])
		{
			Com_PrintError(CON_CHANNEL_ANIM, "ERROR: ParsePhysicsCollMap: EOF without closing brace");
			return 0;
		}
		if (!strcmp(token, "}"))
			break;
		if (!strcmp(token, "{"))
		{
			token = Com_Parse(parse);
			if (!token[0])
				break;
			if (!strcmp(token, "curve"))
			{
				Com_PrintError(CON_CHANNEL_ANIM, "ERROR: cannot have curves in collision maps");
				return 0;
			}
			if (!strcmp(token, "mesh"))
			{
				Com_PrintError(CON_CHANNEL_ANIM, "ERROR: cannot have patch terrain in collision maps");
				return 0;
			}
			if (!strcmp(token, "physics_cylinder"))
			{
				if (!XModel_ParsePhysicsCylinderGeom(parse, &geomList->geoms[geomIndex]))
					return 0;
				if (!Com_MatchToken(parse, "}", 0))
					return 0;
				++geomIndex;
			}
			else if (!strcmp(token, "physics_box"))
			{
				if (!XModel_ParsePhysicsBoxGeom(&geomList->geoms[geomIndex], parse))
					return 0;
				if (!Com_MatchToken(parse, "}", 0))
					return 0;
				++geomIndex;
			}
			else
			{
				Com_UngetToken();
				if (!XModel_ParsePhysicsBrushGeom(
				        parse,
				        filename,
				        (int)geomIndex,
				        &geomList->geoms[geomIndex],
				        alloc))
					return 0;
				++geomIndex;
			}
		}
		else if (!SkipEpair(token, parse))
		{
			return 0;
		}
	}

	float mins[3], maxs[3];
	Vec3Set(mins, FLT_MAX, FLT_MAX, FLT_MAX);
	Vec3Set(maxs, -FLT_MAX, -FLT_MAX, -FLT_MAX);
	if (geom_count > 0)
	{
		PhysGeomInfo *geom = geomList->geoms;
		for (geomIndex = 0; geomIndex < geom_count; ++geomIndex, ++geom)
		{
			float geomMins[3], geomMaxs[3];
			XModel_CalcPhysicsGeomBounds(
			    geom,
			    geomMins,
			    geomMaxs);
			maxs[0] = I_fmax(maxs[0], geomMaxs[0]);
			maxs[1] = I_fmax(maxs[1], geomMaxs[1]);
			maxs[2] = I_fmax(maxs[2], geomMaxs[2]);
			mins[0] = I_fmin(mins[0], geomMins[0]);
			mins[1] = I_fmin(mins[1], geomMins[1]);
			mins[2] = I_fmin(mins[2], geomMins[2]);
		}
	}
	Vec3Add(maxs, mins, geomList->mass.centerOfMass);
	Vec3Scale(geomList->mass.centerOfMass, 0.5f, geomList->mass.centerOfMass);
	return geomList;
}

/*
=============
XModel_LoadPhysicsCollMap
=============
*/
PhysGeomList *XModel_LoadPhysicsCollMap(
	const char *name,
	bool use_phys_collmaps,
	void *(*alloc)(int))
{
	char buffer[1024];
	char *file;
	const char *parse;
	int fileSize;
	unsigned int geomCount;
	PhysGeomList *geomList;

	if (use_phys_collmaps)
	{
		if (Com_sprintf(buffer, sizeof(buffer), "phys_collmaps/%s.map", name) < 0)
		{
			Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", buffer);
			return 0;
		}
	}
	else if (Com_sprintf(buffer, sizeof(buffer), "collmaps/%s.map", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", buffer);
		return 0;
	}

	fileSize = FS_ReadFile(buffer, (void **)&file);
	if (fileSize < 0)
	{
		return 0;
	}
	if (!fileSize)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: physics collmap '%s' has 0 length\n",
		               name);
		FS_FreeFile(file);
		return 0;
	}

	parse = file;
	geomCount = Xmodel_CountPhysicsCollMapGeoms(&parse, buffer);
	FS_FreeFile(file);
	if (!geomCount)
		return 0;
	fileSize = FS_ReadFile(buffer, (void **)&file);
	parse = file;
	geomList = XModel_ParsePhysicsCollMap(&parse, buffer, geomCount, alloc);
	FS_FreeFile(file);
	return geomList;
}

