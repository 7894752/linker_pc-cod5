/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef CM_TRACE_TYPES_H
#define CM_TRACE_TYPES_H

struct cbrush_t;
struct cmodel_t;
struct PhysGeomList;

struct TraceCheckCount
{
	int global;
	int *partitions;
};

struct TraceThreadInfo
{
	TraceCheckCount checkcount;
	cbrush_t *box_brush;
	cmodel_t *box_model;
	PhysGeomList **geoms;
};

#endif
