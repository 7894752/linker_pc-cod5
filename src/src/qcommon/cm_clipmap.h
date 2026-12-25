/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef CM_CLIPMAP_H
#define CM_CLIPMAP_H

#include "../universal/q_shared.h"
#include "../universal/com_math.h"

struct XModel;
struct dmaterial_t;
struct cbrushside_t;
struct cbrush_t;
struct CollisionBorder;
struct CollisionPartition;
struct CollisionAabbTree;
struct MapEnts;
struct DynEntityDef;
struct DynEntityPose;
struct DynEntityClient;
struct DynEntityServer;
struct DynEntityColl;
struct PhysConstraint;

struct cStaticModel_s
{
	unsigned short writable;
	XModel *xmodel;
	vec3_t origin;
	vec3_t invScaledAxis[3];
	vec3_t absmin;
	vec3_t absmax;
};

struct cNode_t
{
	cplane_t *plane;
	short children[2];
};

struct cLeafBrushNodeLeaf_t
{
	unsigned short *brushes;
};

struct cLeafBrushNodeChildren_t
{
	float dist;
	float range;
	unsigned short childOffset[2];
};

union cLeafBrushNodeData_t
{
	cLeafBrushNodeLeaf_t leaf;
	cLeafBrushNodeChildren_t children;
};

struct cLeafBrushNode_s
{
	unsigned char axis;
	short leafBrushCount;
	int contents;
	cLeafBrushNodeData_t data;
};

struct cLeaf_t
{
	unsigned short firstCollAabbIndex;
	unsigned short collAabbCount;
	int brushContents;
	int terrainContents;
	vec3_t mins;
	vec3_t maxs;
	int leafBrushNode;
	short cluster;
};

struct cmodel_t
{
	vec3_t mins;
	vec3_t maxs;
	float radius;
	cLeaf_t leaf;
};

struct clipMap_t
{
	const char *name;
	int isInUse;
	int planeCount;
	cplane_t *planes;
	unsigned int numStaticModels;
	cStaticModel_s *staticModelList;
	unsigned int numMaterials;
	dmaterial_t *materials;
	unsigned int numBrushSides;
	cbrushside_t *brushsides;
	unsigned int numBrushEdges;
	unsigned char *brushEdges;
	unsigned int numNodes;
	cNode_t *nodes;
	unsigned int numLeafs;
	cLeaf_t *leafs;
	unsigned int leafbrushNodesCount;
	cLeafBrushNode_s *leafbrushNodes;
	unsigned int numLeafBrushes;
	unsigned short *leafbrushes;
	unsigned int numLeafSurfaces;
	unsigned int *leafsurfaces;
	unsigned int vertCount;
	vec3_t *verts;
	unsigned int numBrushVerts;
	vec3_t *brushVerts;
	unsigned int nuinds;
	unsigned short *uinds;
	int triCount;
	unsigned short *triIndices;
	unsigned char *triEdgeIsWalkable;
	int borderCount;
	CollisionBorder *borders;
	int partitionCount;
	CollisionPartition *partitions;
	int aabbTreeCount;
	CollisionAabbTree *aabbTrees;
	unsigned int numSubModels;
	cmodel_t *cmodels;
	unsigned short numBrushes;
	cbrush_t *brushes;
	int numClusters;
	int clusterBytes;
	unsigned char *visibility;
	int vised;
	MapEnts *mapEnts;
	cbrush_t *box_brush;
	cmodel_t box_model;
	unsigned short originalDynEntCount;
	unsigned short dynEntCount[4];
	DynEntityDef *dynEntDefList[2];
	DynEntityPose *dynEntPoseList[2];
	DynEntityClient *dynEntClientList[2];
	DynEntityServer *dynEntServerList[2];
	DynEntityColl *dynEntCollList[4];
	int num_constraints;
	PhysConstraint *constraints;
	unsigned int checksum;
};

struct leafList_s
{
	int count;
	int maxcount;
	int overflowed;
	unsigned short *list;
	float bounds[2][3];
	int lastLeaf;
};

extern clipMap_t cm;

int BoxOnPlaneSide( const float emins[3], const float emaxs[3], const cplane_s *p );
void CM_BoxLeafnums_r( leafList_s *ll, int nodenum );
void CM_LoadStaticModels( void );

#endif
