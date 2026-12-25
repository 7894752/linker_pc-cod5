/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../universal/aabbtree.h"
#include "../database/db_assettypes.h"
#include "../xanim/xmodel.h"
#include "r_xsurface.h"

extern void XSurfaceTransfer( const XVertexBuffer *surfVerts, GfxPackedVertex *verts0, GfxPackedVertex *verts1, int vertCount );

int marker_r_xsurface_load_obj;

typedef unsigned int uint32_t;

#define XSURFACE_COLLISION_LEAF_TWO_TRIANGLES 0x8000
#define XSURFACE_COLLISION_LEAF_FLAG 0x8000
#define XSURFACE_COLLISION_MAX_NODES 8192
#define XSURFACE_COLLISION_MAX_LEAF_ITEMS 16
#define XSURFACE_QUANTIZE_MAX 0xFFFF
#define XSURFACE_MAX_RIGID_VERT_LISTS 129

static inline short ConsumeShort( const unsigned char **pos )
{
	union
	{
		unsigned char b[sizeof( short )];
		short s;
	} u;

	memcpy( u.b, *pos, sizeof( short ) );
	*pos += sizeof( short );
	return u.s;
}

static inline float ConsumeFloat( const unsigned char **pos )
{
	union
	{
		unsigned char b[sizeof( float )];
		float f;
	} u;

	memcpy( u.b, *pos, sizeof( float ) );
	*pos += sizeof( float );
	return u.f;
}

/*
=============
ReadBlend
=============
*/
static void ReadBlend( XSurface *surface, int partBits[], XBlendLoadInfo *weight, const byte **position )
{
	int bone = ConsumeShort( position );
	partBits[bone >> 5] |= 0x80000000u >> (bone & 31);
	int boneOffset = bone * sizeof( XVertexInfo_s );
	weight->boneOffset = (unsigned short)boneOffset;
	weight->boneWeight = (unsigned short)ConsumeShort( position );
}

/*
=============
XSurfaceBuildCollisionTree
=============
*/
void XSurfaceBuildCollisionTree( XSurface *surface, unsigned int vertListIndex, void *(*alloc)(int) )
{
	XRigidVertList *vertList = &surface->vertList[vertListIndex];
	XSurfaceCollisionTree *tree = (XSurfaceCollisionTree *)alloc( sizeof( XSurfaceCollisionTree ) );
	vertList->collisionTree = tree;

	GenericAabbTreeOptions options;
	memset( &options, 0, sizeof( options ) );
	options.reorderBounds = 1;
	options.nodes = (GenericAabbTree *)malloc( XSURFACE_COLLISION_MAX_NODES * sizeof( GenericAabbTree ) );
	options.maxNodes = XSURFACE_COLLISION_MAX_NODES;
	options.minItemsPerLeaf = 1;
	options.maxLeafItems = XSURFACE_COLLISION_MAX_LEAF_ITEMS;

	float surfMins[3], surfMaxs[3];
	ClearBounds( surfMins, surfMaxs );

	tree->leafs = NULL;
	bool secondPass = false;
	unsigned int startTri = vertList->triOffset;
	unsigned int endTri = startTri + vertList->triCount;
	unsigned int leafCount;
	unsigned int index;
	float prevMins[3], prevMaxs[3];

	for ( ;; )
	{
		leafCount = 0;
		ClearBounds( prevMins, prevMaxs );
		bool hasPrev = false;

		for ( index = startTri; index != endTri; ++index )
		{
			float triMins[3], triMaxs[3];
			ClearBounds( triMins, triMaxs );
			AddPointToBounds( surface->verts0[surface->triIndices[index * 3 + 0]].xyz, triMins, triMaxs );
			AddPointToBounds( surface->verts0[surface->triIndices[index * 3 + 1]].xyz, triMins, triMaxs );
			AddPointToBounds( surface->verts0[surface->triIndices[index * 3 + 2]].xyz, triMins, triMaxs );
			ExpandBounds( triMins, triMaxs, surfMins, surfMaxs );

			if ( hasPrev )
			{
				float delta[3];
				Vec3Sub( prevMaxs, prevMins, delta );
				float prevVol = delta[0] * delta[1] * delta[2];
				Vec3Sub( triMaxs, triMins, delta );
				float triVol = delta[0] * delta[1] * delta[2];
				ExpandBounds( triMins, triMaxs, prevMins, prevMaxs );
				Vec3Sub( prevMaxs, prevMins, delta );
				float combinedVol = delta[0] * delta[1] * delta[2];
				if ( combinedVol <= triVol + prevVol )
				{
					if ( secondPass )
					{
						Vec3Copy( prevMins, options.mins[leafCount - 1] );
						Vec3Copy( prevMaxs, options.maxs[leafCount - 1] );
						tree->leafs[leafCount - 1].triangleBeginIndex += XSURFACE_COLLISION_LEAF_TWO_TRIANGLES;
					}
					hasPrev = false;
					continue;
				}
			}

			if ( secondPass )
			{
				tree->leafs[leafCount].triangleBeginIndex = (unsigned short)index;
				Vec3Copy( triMins, options.mins[leafCount] );
				Vec3Copy( triMaxs, options.maxs[leafCount] );
			}
			++leafCount;
			Vec3Copy( triMins, prevMins );
			Vec3Copy( triMaxs, prevMaxs );
			hasPrev = true;
		}

		if ( secondPass )
			break;
		secondPass = true;
		tree->leafs = (XSurfaceCollisionLeaf *)alloc( leafCount * sizeof( XSurfaceCollisionLeaf ) );
		tree->leafCount = leafCount;
		options.mins = (float (*)[3])malloc( leafCount * sizeof( float[3] ) );
		options.maxs = (float (*)[3])malloc( leafCount * sizeof( float[3] ) );
		options.items = tree->leafs;
		options.itemCount = leafCount;
		options.itemSize = sizeof( XSurfaceCollisionLeaf );
	}

	float *trans = tree->trans;
	trans[0] = -surfMins[0];
	trans[1] = -surfMins[1];
	trans[2] = -surfMins[2];
	float surfSize[3];
	Vec3Sub( surfMaxs, surfMins, surfSize );
	tree->scale[0] = (float)(65535.0 / surfSize[0]);
	tree->scale[1] = (float)(65535.0 / surfSize[1]);
	tree->scale[2] = (float)(65535.0 / surfSize[2]);

	unsigned int nodeCount = BuildAabbTree( &options );
	tree->nodeCount = nodeCount;
	tree->nodes = (XSurfaceCollisionNode *)((reinterpret_cast< uint32_t >( alloc( nodeCount * sizeof( XSurfaceCollisionNode ) + 15 ) ) + 15) & ~15);

	for ( index = 0; index != nodeCount; ++index )
	{
		XSurfaceCollisionNode *outNode = &tree->nodes[index];
		GenericAabbTree *builtNode = &options.nodes[index];
		int endItem = builtNode->itemCount + builtNode->firstItem;
		float nodeMins[3], nodeMaxs[3];
		ClearBounds( nodeMins, nodeMaxs );
		for ( int itemIndex = builtNode->firstItem; itemIndex != endItem; ++itemIndex )
			ExpandBounds( options.mins[itemIndex], options.maxs[itemIndex], nodeMins, nodeMaxs );

		int v;
		v = (int)(unsigned int)((tree->trans[0] + nodeMins[0]) * tree->scale[0] - 0.5);
		outNode->aabb.mins[0] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[1] + nodeMins[1]) * tree->scale[1] - 0.5);
		outNode->aabb.mins[1] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[2] + nodeMins[2]) * tree->scale[2] - 0.5);
		outNode->aabb.mins[2] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[0] + nodeMaxs[0]) * tree->scale[0] + 0.5);
		outNode->aabb.maxs[0] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[1] + nodeMaxs[1]) * tree->scale[1] + 0.5);
		outNode->aabb.maxs[1] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));
		v = (int)(unsigned int)((tree->trans[2] + nodeMaxs[2]) * tree->scale[2] + 0.5);
		outNode->aabb.maxs[2] = (unsigned short)(v < 0 ? 0 : (v > XSURFACE_QUANTIZE_MAX ? XSURFACE_QUANTIZE_MAX : v));

		if ( builtNode->childCount )
		{
			outNode->childBeginIndex = (unsigned short)builtNode->firstChild;
			outNode->childCount = (unsigned short)builtNode->childCount;
		}
		else
		{
			outNode->childBeginIndex = (unsigned short)builtNode->firstItem;
			outNode->childCount = (unsigned short)(builtNode->itemCount + XSURFACE_COLLISION_LEAF_FLAG);
		}
	}

	free( options.mins );
	free( options.maxs );
	free( options.nodes );
}

/*
=============
XModelReadSurface
=============
*/
void XModelReadSurface( XModel *model, const byte **position, void *(*alloc)(int), XSurface *surface, int surfaceIndex )
{
	XRigidVertList rigidVertListArray[XSURFACE_MAX_RIGID_VERT_LISTS];
	int i, j;
	int weightCount[4];
	int vertListCount, totalRigidVerts;
	memset( weightCount, 0, sizeof( weightCount ) );
	surface->tileMode = **position;
	*position += 3;
	surface->vertCount = ConsumeShort( position );
	surface->triCount = ConsumeShort( position );
	vertListCount = 0;
	totalRigidVerts = 0;
	for ( ;; )
	{
		iassert( vertListCount < ARRAY_COUNT( rigidVertListArray ) );
		XRigidVertList *rigidList = &rigidVertListArray[vertListCount];
		rigidList->vertCount = ConsumeShort( position );
		if ( !rigidList->vertCount )
			break;
		int localBoneIndex = (unsigned short)ConsumeShort( position );
		rigidList->boneOffset = (unsigned short)(localBoneIndex << 6);
		totalRigidVerts += rigidList->vertCount;
		++vertListCount;
	}
	bool deformed = totalRigidVerts != surface->vertCount;
	if ( deformed )
		vertListCount = 0;
	surface->deformed = deformed;
	int blendCount;
	if ( vertListCount != 1 )
		blendCount = ConsumeShort( position );
	else
	{
		int bone = rigidVertListArray[0].boneOffset / sizeof( XVertexInfo_s );
		blendCount = 0;
		surface->partBits[bone >> 5] |= 0x80000000u >> (bone & 31);
	}
	int size = surface->vertCount * sizeof( XVertexInfo_s ) + blendCount * sizeof( XBlendLoadInfo );
	XVertexBuffer *vertices = (XVertexBuffer *)Hunk_AllocateTempMemoryInternal( size );
	XVertexBuffer *vertex = vertices;
	for ( j = 0; j < surface->vertCount; ++j )
	{
		XVertexInfo_s *verts = &vertex->v;
		verts->normal[0] = ConsumeFloat( position );
		verts->normal[1] = ConsumeFloat( position );
		verts->normal[2] = ConsumeFloat( position );
		verts->color.packed = (*position)[0] | ((*position)[1] << 8) | ((*position)[2] << 16) | ((*position)[3] << 24);
		*position += 4;
		verts->texCoordX = ConsumeFloat( position );
		verts->texCoordY = ConsumeFloat( position );
		verts->binormal[0] = ConsumeFloat( position );
		verts->binormal[1] = ConsumeFloat( position );
		verts->binormal[2] = ConsumeFloat( position );
		verts->tangent[0] = ConsumeFloat( position );
		verts->tangent[1] = ConsumeFloat( position );
		verts->tangent[2] = ConsumeFloat( position );
		if ( vertListCount != 1 )
		{
			byte numWeights = **position;
			++*position;
			verts->numWeights = numWeights;
			++weightCount[numWeights];
			int bone = ConsumeShort( position );
			surface->partBits[bone >> 5] |= 0x80000000u >> (bone & 31);
			verts->boneOffset = (short)(bone * sizeof( XVertexInfo_s ));
			verts->offset[0] = ConsumeFloat( position );
			verts->offset[1] = ConsumeFloat( position );
			verts->offset[2] = ConsumeFloat( position );
			vertex = (XVertexBuffer *)vertex->w;
			if ( numWeights )
			{
				for ( i = 0; i < numWeights; ++i )
				{
					ReadBlend( surface, surface->partBits, (XBlendLoadInfo *)vertex, position );
					vertex = (XVertexBuffer *)((XBlendLoadInfo *)vertex + 1);
				}
			}
		}
		else
		{
			verts->numWeights = 0;
			verts->boneOffset = rigidVertListArray[0].boneOffset;
			verts->offset[0] = ConsumeFloat( position );
			verts->offset[1] = ConsumeFloat( position );
			verts->offset[2] = ConsumeFloat( position );
			vertex = (XVertexBuffer *)vertex->w;
		}
	}
	size = (surface->triCount + 1) * 3 * sizeof( unsigned short );
	surface->triIndices = (unsigned short *)alloc( size );
	int indexCount;
	for ( indexCount = 0; indexCount < surface->triCount * 3; ++indexCount )
		surface->triIndices[indexCount] = ConsumeShort( position );
	if ( vertListCount == 1 )
	{
		int removed = 0, writeIndex = 0, oldCount = indexCount / 3;
		for ( int readIndex = 0; readIndex < indexCount; readIndex += 3 )
		{
			int a = surface->triIndices[readIndex], b = surface->triIndices[readIndex + 1], c = surface->triIndices[readIndex + 2];
			if ( writeIndex < readIndex )
			{
				surface->triIndices[writeIndex] = a;
				surface->triIndices[writeIndex + 1] = b;
				surface->triIndices[writeIndex + 2] = c;
			}
			for ( int other = readIndex + 3; other < indexCount; other += 3 )
			{
				if ( (surface->triIndices[other] == a && surface->triIndices[other + 1] == b && surface->triIndices[other + 2] == c) ||
					(surface->triIndices[other] == b && surface->triIndices[other + 1] == c && surface->triIndices[other + 2] == a) ||
					(surface->triIndices[other] == c && surface->triIndices[other + 1] == a && surface->triIndices[other + 2] == b) )
				{
					++removed;
					writeIndex -= 3;
					break;
				}
			}
			writeIndex += 3;
		}
		if ( removed )
		{
			surface->triCount = (unsigned short)(surface->triCount - removed);
			indexCount = surface->triCount * 3;
			printf( "deleted %d duplicate polys from %d poly mesh %s\n", removed, oldCount, model->name ? model->name : "(null)" );
		}
	}
	int triIndex = 0, vertLimit = 0;
	for ( j = 0; j < vertListCount; ++j )
	{
		int startTriIndex = triIndex;
		rigidVertListArray[j].triOffset = (unsigned short)startTriIndex;
		vertLimit += rigidVertListArray[j].vertCount;
		while ( triIndex < surface->triCount && surface->triIndices[triIndex * 3] < vertLimit )
			++triIndex;
		rigidVertListArray[j].triCount = (unsigned short)(triIndex - startTriIndex);
	}
	if ( vertListCount == 1 )
	{
		unsigned short *remap = (unsigned short *)Hunk_AllocateTempMemoryInternal( surface->vertCount * sizeof( unsigned short ) );
		memset( remap, 0, surface->vertCount * sizeof( unsigned short ) );
		unsigned short *indices = surface->triIndices;
		remap[indices[0]] = 1;
		remap[indices[1]] = 1;
		remap[indices[2]] = 1;
		int count = surface->triCount * 3;
		for ( int index = 3; index < count; index += 3 )
		{
			int best = index, bestScore = 0;
			for ( int other = index; other < count; other += 3 )
			{
				int a = indices[other], b = indices[other + 1], c = indices[other + 2];
				int score = ((remap[a] + remap[b] + remap[c] + 1) << 24) - a - b - c;
				if ( score > bestScore )
				{
					best = other;
					bestScore = score;
				}
			}
			unsigned short a = indices[best], b = indices[best + 1], c = indices[best + 2];
			remap[a] = 1;
			remap[b] = 1;
			remap[c] = 1;
			if ( best != index )
			{
				indices[best] = indices[index];
				indices[best + 1] = indices[index + 1];
				indices[best + 2] = indices[index + 2];
				indices[index] = a;
				indices[index + 1] = b;
				indices[index + 2] = c;
			}
		}
		memset( remap, 0, surface->vertCount * sizeof( unsigned short ) );
		int next = 1;
		for ( int index = 0; index < count; ++index )
		{
			int old = indices[index];
			if ( !remap[old] )
				remap[old] = (unsigned short)next++;
			indices[index] = (unsigned short)(remap[old] - 1);
		}
		int index = 0;
		if ( index < surface->vertCount )
		{
			XVertexInfo_s *rigidVertices = (XVertexInfo_s *)vertices;
			const XVertexInfo_s *currentVertex = rigidVertices;
			do
			{
				int source = index;
				int destination = remap[source] - 1;
				if ( source != destination )
				{
					XVertexInfo_s temporary[2];
					temporary[1] = *currentVertex;
					int slot = 0;
					do
					{
						temporary[slot] = rigidVertices[destination];
						slot = 1 - slot;
						rigidVertices[destination] = temporary[slot];
						remap[source] = (unsigned short)(source + 1);
						source = destination;
						destination = remap[source] - 1;
					} while ( source != destination );
				}
				++index;
				++currentVertex;
			} while ( index < surface->vertCount );
		}
		Hunk_FreeTempMemory( remap );
	}
	if ( surface->triCount & 1 )
	{
		surface->triIndices[indexCount] = surface->triIndices[indexCount - 1];
		surface->triIndices[indexCount + 1] = surface->triIndices[indexCount - 1];
		surface->triIndices[indexCount + 2] = surface->triIndices[indexCount - 1];
		++surface->triCount;
	}
	surface->vertList = vertListCount ? (XRigidVertList *)alloc( vertListCount * sizeof( XRigidVertList ) ) : 0;
	surface->vertListCount = vertListCount;
	memcpy( surface->vertList, rigidVertListArray, vertListCount * sizeof( XRigidVertList ) );
	int packedVertexBytes = surface->vertCount * sizeof( GfxPackedVertex );
	surface->verts0 = (GfxPackedVertex *)alloc( packedVertexBytes );
	model->memUsage += packedVertexBytes;
	XSurfaceTransfer( vertices, surface->verts0, surface->verts0, surface->vertCount );
	if ( deformed )
	{
		unsigned short *group0 = 0, *group1 = 0, *group2 = 0, *group3 = 0;
		if ( weightCount[0] )
			group0 = (unsigned short *)alloc( weightCount[0] * 2 );
		if ( weightCount[1] )
			group1 = (unsigned short *)alloc( weightCount[1] * 6 );
		if ( weightCount[2] )
			group2 = (unsigned short *)alloc( weightCount[2] * 10 );
		if ( weightCount[3] )
			group3 = (unsigned short *)alloc( weightCount[3] * 14 );
		for ( i = 0; i < 4; ++i )
			surface->vertInfo.vertCount[i] = (short)weightCount[i];
		vertex = vertices;
		unsigned short *cursor0 = group0, *cursor1 = group1, *cursor2 = group2, *cursor3 = group3;
		for ( j = 0; j < surface->vertCount; ++j )
		{
			unsigned short *output, *blendOutput;
			switch ( vertex->v.numWeights )
			{
			case 0:
				output = cursor0;
				blendOutput = 0;
				++cursor0;
				break;
			case 1:
				output = cursor1;
				blendOutput = cursor1 + 1;
				cursor1 += 3;
				break;
			case 2:
				output = cursor2;
				blendOutput = cursor2 + 1;
				cursor2 += 5;
				break;
			default:
				output = cursor3;
				blendOutput = cursor3 + 1;
				cursor3 += 7;
				break;
			}
			*output = vertex->v.boneOffset;
			byte weights = vertex->v.numWeights;
			vertex = (XVertexBuffer *)vertex->w;
			if ( weights )
			{
				for ( i = 0; i < weights; ++i )
				{
					XBlendLoadInfo *blend = (XBlendLoadInfo *)vertex;
					blendOutput[0] = blend->boneOffset;
					blendOutput[1] = blend->boneWeight;
					blendOutput += 2;
					vertex = (XVertexBuffer *)((XBlendLoadInfo *)vertex + 1);
				}
			}
		}
		size = surface->vertInfo.vertCount[0] * 2 + surface->vertInfo.vertCount[1] * 6 + surface->vertInfo.vertCount[2] * 10 + surface->vertInfo.vertCount[3] * 14;
		unsigned short *vertsBlendOut = size ? (unsigned short *)alloc( size ) : 0;
		model->memUsage += size;
		surface->vertInfo.vertsBlend = vertsBlendOut;
		if ( surface->vertInfo.vertCount[0] )
		{
			cursor0 = group0;
			int j = 0;
			while ( j < surface->vertInfo.vertCount[0] )
			{
				*vertsBlendOut++ = *cursor0;
				++j;
				++cursor0;
			}
		}
		if ( surface->vertInfo.vertCount[1] )
		{
			for ( j = 0; j < surface->vertInfo.vertCount[1]; ++j )
			{
				*vertsBlendOut++ = group1[j * 3];
				*vertsBlendOut++ = group1[j * 3 + 1];
				*vertsBlendOut++ = group1[j * 3 + 2];
			}
		}
		if ( surface->vertInfo.vertCount[2] )
		{
			for ( j = 0; j < surface->vertInfo.vertCount[2]; ++j )
			{
				*vertsBlendOut++ = group2[j * 5];
				*vertsBlendOut++ = group2[j * 5 + 1];
				*vertsBlendOut++ = group2[j * 5 + 2];
				*vertsBlendOut++ = group2[j * 5 + 3];
				*vertsBlendOut++ = group2[j * 5 + 4];
			}
		}
		if ( surface->vertInfo.vertCount[3] )
		{
			for ( j = 0; j < surface->vertInfo.vertCount[3]; ++j )
			{
				*vertsBlendOut++ = group3[j * 7];
				*vertsBlendOut++ = group3[j * 7 + 1];
				*vertsBlendOut++ = group3[j * 7 + 2];
				*vertsBlendOut++ = group3[j * 7 + 3];
				*vertsBlendOut++ = group3[j * 7 + 4];
				*vertsBlendOut++ = group3[j * 7 + 5];
				*vertsBlendOut++ = group3[j * 7 + 6];
			}
		}
		iassert( (byte *)vertsBlendOut - (byte *)(surface->vertInfo.vertsBlend) == size );
	}
	iassert( surface->deformed == (surface->vertListCount == 0) );
	for ( i = 0; i != (int)surface->vertListCount; ++i )
		XSurfaceBuildCollisionTree( surface, i, alloc );
	Hunk_FreeTempMemory( vertices );
}
