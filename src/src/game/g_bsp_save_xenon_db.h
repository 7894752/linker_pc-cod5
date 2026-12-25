/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef G_BSP_SAVE_XENON_DB_H
#define G_BSP_SAVE_XENON_DB_H
PathData *varPathData;
PathData *streamPathData;
PathData *outPathData;
GameWorldSp *varGameWorldSp;
GameWorldSp *streamGameWorldSp;
GameWorldSp *outGameWorldSp;
GameWorldSp * *varGameWorldSpPtr;
GameWorldSp * *streamGameWorldSpPtr;
GameWorldSp * *outGameWorldSpPtr;
GameWorldMp *varGameWorldMp;
GameWorldMp *streamGameWorldMp;
GameWorldMp *outGameWorldMp;
GameWorldMp * *varGameWorldMpPtr;
GameWorldMp * *streamGameWorldMpPtr;
GameWorldMp * *outGameWorldMpPtr;

extern pathbasenode_t *streampathbasenode_t;
extern pathnode_t *streampathnode_t;
extern pathnode_tree_t *streampathnode_tree_t;
extern pathbasenode_t *varpathbasenode_t;
extern pathnode_t *varpathnode_t;
extern pathnode_tree_t *varpathnode_tree_t;

static PathData *AllocSave_PathData();
static GameWorldSp *AllocSave_GameWorldSp();
static GameWorldSp * *AllocSave_GameWorldSpPtr();
static GameWorldMp *AllocSave_GameWorldMp();
static GameWorldMp * *AllocSave_GameWorldMpPtr();

void Save_PathData( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPathData, sizeof( PathData ), (void **)&outPathData );
	varuint = &varPathData->nodeCount;
	streamuint = &streamPathData->nodeCount;
	outuint = &outPathData->nodeCount;
	Save_uint( false );
	if ( varPathData->nodes )
	{
		assert( !DB_FindStreamData( varPathData->nodes ) );
		outPathData->nodes = AllocSave_pathnode_t();
		varpathnode_t = varPathData->nodes;
		streampathnode_t = outPathData->nodes;
		DB_AddStreamPointer( varPathData->nodes, outPathData->nodes );
		outPathData->nodes = reinterpret_cast< pathnode_t * >( 0xFFFFFFFF );
		Save_pathnode_tArray( true, varPathData->nodeCount );
	}
	DB_PushStreamPos( XFILE_BLOCK_RUNTIME );
	if ( varPathData->basenodes )
	{
		assert( !DB_FindStreamData( varPathData->basenodes ) );
		outPathData->basenodes = AllocSave_pathbasenode_t();
		varpathbasenode_t = varPathData->basenodes;
		streampathbasenode_t = outPathData->basenodes;
		DB_AddStreamPointer( varPathData->basenodes, outPathData->basenodes );
		outPathData->basenodes = reinterpret_cast< pathbasenode_t * >( 0xFFFFFFFF );
		Save_pathbasenode_tArray( true, varPathData->nodeCount );
	}
	DB_PopStreamPos();
	varuint = &varPathData->chainNodeCount;
	streamuint = &streamPathData->chainNodeCount;
	outuint = &outPathData->chainNodeCount;
	Save_uint( false );
	if ( varPathData->chainNodeForNode )
	{
		assert( !DB_FindStreamData( varPathData->chainNodeForNode ) );
		outPathData->chainNodeForNode = AllocSave_UnsignedShort();
		varUnsignedShort = varPathData->chainNodeForNode;
		streamUnsignedShort = outPathData->chainNodeForNode;
		DB_AddStreamPointer( varPathData->chainNodeForNode, outPathData->chainNodeForNode );
		outPathData->chainNodeForNode = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_UnsignedShortArray( true, varPathData->nodeCount );
	}
	if ( varPathData->nodeForChainNode )
	{
		assert( !DB_FindStreamData( varPathData->nodeForChainNode ) );
		outPathData->nodeForChainNode = AllocSave_UnsignedShort();
		varUnsignedShort = varPathData->nodeForChainNode;
		streamUnsignedShort = outPathData->nodeForChainNode;
		DB_AddStreamPointer( varPathData->nodeForChainNode, outPathData->nodeForChainNode );
		outPathData->nodeForChainNode = reinterpret_cast< unsigned short * >( 0xFFFFFFFF );
		Save_UnsignedShortArray( true, varPathData->nodeCount );
	}
	varint = &varPathData->visBytes;
	streamint = &streamPathData->visBytes;
	outint = &outPathData->visBytes;
	Save_int( false );
	if ( varPathData->pathVis )
	{
		assert( !DB_FindStreamData( varPathData->pathVis ) );
		outPathData->pathVis = AllocSave_byte();
		varbyte = varPathData->pathVis;
		streambyte = outPathData->pathVis;
		DB_AddStreamPointer( varPathData->pathVis, outPathData->pathVis );
		outPathData->pathVis = reinterpret_cast< unsigned char * >( 0xFFFFFFFF );
		Save_byteArray( true, varPathData->visBytes );
	}
	varint = &varPathData->nodeTreeCount;
	streamint = &streamPathData->nodeTreeCount;
	outint = &outPathData->nodeTreeCount;
	Save_int( false );
	if ( varPathData->nodeTree )
	{
		assert( !DB_FindStreamData( varPathData->nodeTree ) );
		outPathData->nodeTree = AllocSave_pathnode_tree_t();
		varpathnode_tree_t = varPathData->nodeTree;
		streampathnode_tree_t = outPathData->nodeTree;
		DB_AddStreamPointer( varPathData->nodeTree, outPathData->nodeTree );
		outPathData->nodeTree = reinterpret_cast< pathnode_tree_t * >( 0xFFFFFFFF );
		Save_pathnode_tree_tArray( true, varPathData->nodeTreeCount );
	}
}

void Save_GameWorldSp( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_GAMEWORLD_SP, varGameWorldSp );
	Save_Stream( atStreamStart, varGameWorldSp, sizeof( GameWorldSp ), (void **)&outGameWorldSp );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varGameWorldSp->name;
	streamXString = &streamGameWorldSp->name;
	outXString = &outGameWorldSp->name;
	Save_XString( false );
	varPathData = &varGameWorldSp->path;
	streamPathData = &streamGameWorldSp->path;
	outPathData = &outGameWorldSp->path;
	Save_PathData( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_GameWorldMp( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_GAMEWORLD_MP, varGameWorldMp );
	Save_Stream( atStreamStart, varGameWorldMp, sizeof( GameWorldMp ), (void **)&outGameWorldMp );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varGameWorldMp->name;
	streamXString = &streamGameWorldMp->name;
	outXString = &outGameWorldMp->name;
	Save_XString( false );
	varPathData = &varGameWorldMp->path;
	streamPathData = &streamGameWorldMp->path;
	outPathData = &outGameWorldMp->path;
	Save_PathData( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

void Save_GameWorldSpPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGameWorldSpPtr, sizeof( GameWorldSp * ), (void **)&outGameWorldSpPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varGameWorldSpPtr )
	{
		*outGameWorldSpPtr = reinterpret_cast< GameWorldSp * >( DB_FindStreamData( *varGameWorldSpPtr ) );
		assert( *outGameWorldSpPtr != reinterpret_cast< GameWorldSp * >( 0xFFFFFFFF ) );
		if ( !*outGameWorldSpPtr )
		{
			*outGameWorldSpPtr = AllocSave_GameWorldSp();
			varGameWorldSp = *varGameWorldSpPtr;
			streamGameWorldSp = *outGameWorldSpPtr;
			DB_AddStreamData( *varGameWorldSpPtr, DB_ConvertPointerToAlias( streamGameWorldSpPtr, reinterpret_cast< unsigned int * >( outGameWorldSpPtr ) ) );
			Save_GameWorldSp( true );
		}
	}
	DB_PopStreamPos();
}

void Save_GameWorldMpPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varGameWorldMpPtr, sizeof( GameWorldMp * ), (void **)&outGameWorldMpPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varGameWorldMpPtr )
	{
		*outGameWorldMpPtr = reinterpret_cast< GameWorldMp * >( DB_FindStreamData( *varGameWorldMpPtr ) );
		assert( *outGameWorldMpPtr != reinterpret_cast< GameWorldMp * >( 0xFFFFFFFF ) );
		if ( !*outGameWorldMpPtr )
		{
			*outGameWorldMpPtr = AllocSave_GameWorldMp();
			varGameWorldMp = *varGameWorldMpPtr;
			streamGameWorldMp = *outGameWorldMpPtr;
			DB_AddStreamData( *varGameWorldMpPtr, DB_ConvertPointerToAlias( streamGameWorldMpPtr, reinterpret_cast< unsigned int * >( outGameWorldMpPtr ) ) );
			Save_GameWorldMp( true );
		}
	}
	DB_PopStreamPos();
}

void Mark_PathData( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPathData, sizeof( PathData ) );
	if ( varPathData->nodes )
	{
		varpathnode_t = varPathData->nodes;
		DB_AddStreamData( varPathData->nodes, 0xFFFFFFFF );
		Mark_pathnode_tArray( true, varPathData->nodeCount );
	}
	if ( varPathData->basenodes )
	{
		varpathbasenode_t = varPathData->basenodes;
		DB_AddStreamData( varPathData->basenodes, 0xFFFFFFFF );
		Mark_pathbasenode_tArray( true, varPathData->nodeCount );
	}
	if ( varPathData->chainNodeForNode )
	{
		varUnsignedShort = varPathData->chainNodeForNode;
		DB_AddStreamData( varPathData->chainNodeForNode, 0xFFFFFFFF );
		Mark_UnsignedShortArray( true, varPathData->nodeCount );
	}
	if ( varPathData->nodeForChainNode )
	{
		varUnsignedShort = varPathData->nodeForChainNode;
		DB_AddStreamData( varPathData->nodeForChainNode, 0xFFFFFFFF );
		Mark_UnsignedShortArray( true, varPathData->nodeCount );
	}
	if ( varPathData->pathVis )
	{
		varbyte = varPathData->pathVis;
		DB_AddStreamData( varPathData->pathVis, 0xFFFFFFFF );
		Mark_byteArray( true, varPathData->visBytes );
	}
	if ( varPathData->nodeTree )
	{
		varpathnode_tree_t = varPathData->nodeTree;
		DB_AddStreamData( varPathData->nodeTree, 0xFFFFFFFF );
		Mark_pathnode_tree_tArray( true, varPathData->nodeTreeCount );
	}
}

void Mark_GameWorldSp( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGameWorldSp, sizeof( GameWorldSp ) );
	varXString = &varGameWorldSp->name;
	Mark_XString( false );
	varPathData = &varGameWorldSp->path;
	Mark_PathData( false );
}

void Mark_GameWorldMp( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGameWorldMp, sizeof( GameWorldMp ) );
	varXString = &varGameWorldMp->name;
	Mark_XString( false );
	varPathData = &varGameWorldMp->path;
	Mark_PathData( false );
}

void Mark_GameWorldSpPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGameWorldSpPtr, sizeof( GameWorldSp * ) );
	if ( *varGameWorldSpPtr )
	{
		if ( !DB_FindStreamData( *varGameWorldSpPtr ) )
		{
			varGameWorldSp = *varGameWorldSpPtr;
			DB_AddStreamData( *varGameWorldSpPtr, 0xFFFFFFFF );
			Mark_GameWorldSp( true );
		}
	}
}

void Mark_GameWorldMpPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varGameWorldMpPtr, sizeof( GameWorldMp * ) );
	if ( *varGameWorldMpPtr )
	{
		if ( !DB_FindStreamData( *varGameWorldMpPtr ) )
		{
			varGameWorldMp = *varGameWorldMpPtr;
			DB_AddStreamData( *varGameWorldMpPtr, 0xFFFFFFFF );
			Mark_GameWorldMp( true );
		}
	}
}

static PathData *AllocSave_PathData()
{
	return reinterpret_cast< PathData * >( DB_AllocStreamPos( 3 ) );
}

static GameWorldSp *AllocSave_GameWorldSp()
{
	return reinterpret_cast< GameWorldSp * >( DB_AllocStreamPos( 3 ) );
}

static GameWorldSp * *AllocSave_GameWorldSpPtr()
{
	return reinterpret_cast< GameWorldSp * * >( DB_AllocStreamPos( 3 ) );
}

static GameWorldMp *AllocSave_GameWorldMp()
{
	return reinterpret_cast< GameWorldMp * >( DB_AllocStreamPos( 3 ) );
}

static GameWorldMp * *AllocSave_GameWorldMpPtr()
{
	return reinterpret_cast< GameWorldMp * * >( DB_AllocStreamPos( 3 ) );
}

#endif
