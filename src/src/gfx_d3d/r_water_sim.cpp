/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "../universal/q_shared.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../universal/dvar.h"
#include "../qcommon/qfiles.h"
#include "../qcommon/com_bsp_api.h"
#include "../database/db_assettypes.h"

#define WATERSIM_GRID_DIM 256
#define WATERSIM_GRID_HALF 128
#define WATERSIM_GRID_MASK 255
#define WATERSIM_TILE_DIM 16
#define WATERSIM_TILE_COUNT 256
#define WATERSIM_FREE_VERT_BLOCKS 800
#define WATERSIM_PRIME_ITERATIONS 1000
#define WATERSIM_BSP_VERSION_WATER 26
#define WATERSIM_INVALID_MATERIAL 0xFFFF
#define WATERSIM_TELEPORT_UNINIT (-559038737)
#define WATERSIM_DEFAULT_HEIGHT (-32768)
#define WATERSIM_DVAR_FLAGS_ENABLED 0x5004
#define WATERSIM_DVAR_FLAGS_BASE 0x4000
#define WATERSIM_DVAR_FLAGS_CHEAT 0x4008
#define WATERSIM_LCG_MULT 214013
#define WATERSIM_LCG_INC 2531011

struct GfxWaterVertex
{
	unsigned int pos;
	unsigned int normal;
	GfxColor color;
	unsigned int texCoord;
};

struct WaterSimulationCmdUpdate
{
	unsigned int startTile;
	unsigned int srcBuf;
	unsigned int destBuf;
};

struct tilemesh_t
{
	int srcU;
	int srcV;
	int worldX;
	int worldY;
	int worldZ;
	int lastSkinTime;
	unsigned int baseVertex;
	GfxWaterVertex *lockedData;
};

struct meshExpire_t
{
	unsigned int framesLeft;
	unsigned int baseVertex;
};

template <typename T, int SIZE>
struct fifo_t
{
	unsigned int head;
	unsigned int tail;
	T data[SIZE];

	fifo_t()
	{
		tail = 0;
		head = 0;
	}

	unsigned int next( unsigned int i ) const
	{
		return (i + 1) & (SIZE - 1);
	}

	unsigned int used() const
	{
		return (tail - head) & (SIZE - 1);
	}

	void reset()
	{
		tail = 0;
		head = 0;
	}

	void clear()
	{
		reset();
	}

	void add( const T &item )
	{
		data[tail] = item;
		tail = (tail + 1) & (SIZE - 1);
		if ( head == tail )
			head = (head + 1) & (SIZE - 1);
	}
};

struct tile_t
{
	int srcU;
	int srcV;
	int worldX;
	int worldY;
	int worldZ;
	bool occupied;
	float minMax[2][3];
	unsigned int lastUpdateTime;
	fifo_t<tilemesh_t, 4> meshes;
};

template <typename T>
struct channel_t
{
	enum { PAD_COUNT = 16 / sizeof( T ) };

	__declspec(align(16)) struct cache_t
	{
		T pad0[PAD_COUNT];
		T data[256];
		T pad1[PAD_COUNT];
		int y;
		bool modified;

		cache_t()
		{
			y = -1;
			modified = false;
		}
	};

	T *v;
	unsigned int bufferSize;
	cache_t cache[4];
	int cache_now;

	channel_t()
	{
		v = NULL;
		bufferSize = 0;
		cache_now = 0;
	}

	void Alloc()
	{
		bufferSize = sizeof( T ) * 256 * 256 + 128;
		v = (T *)Z_MallocInternal( bufferSize );
	}

	void Free()
	{
		Z_FreeInternal( v );
	}

	void Clear()
	{
		memset( v, 0, bufferSize );
	}

	T *AddrModify( int x, int y )
	{
		return v + ((y << 8) + x);
	}

	T *Cache( int y, bool write = false, bool flush = false )
	{
		if ( !flush )
		{
			for ( unsigned int i = 0; i < 4; ++i )
			{
				if ( cache[i].y == y )
				{
					cache[i].modified |= write;
					return cache[i].data;
				}
			}
		}

		cache_t &c = cache[cache_now];
		cache_now = (cache_now + 1) & 3;
		if ( c.modified )
		{
			memcpy( v + (c.y << 8), c.data, sizeof( c.data ) );
			c.modified = false;
		}
		if ( flush )
		{
			c.y = -1;
			return NULL;
		}
		c.modified = write;
		c.y = y;
		memcpy( c.data, v + (y << 8), sizeof( c.data ) );
		c.pad0[PAD_COUNT - 1] = c.data[255];
		c.pad1[0] = c.data[0];
		return c.data;
	}

	void Flush()
	{
		for ( int i = 0; i < 4; ++i )
			Cache( 0, false, true );
	}
};

struct waterdata_t
{
	float waveTimeleft;
	channel_t<float4> buffer[2];
	channel_t<short> waterheight;
	channel_t<char> flooroffset;
	channel_t<char> shoredist;
	channel_t<GfxColor> colors;
	unsigned int frame;
	bool enabled;
	int timeDelta;
	Material *sprayMaterial;
	int gridX;
	int gridY;
	int centerU;
	int centerV;
	float localSurfaceDistance;
	float localEyeHeight;
	float speedScale;
	float oldEyePos[3];
	int tileVertCount;
	int tileTriCount[2];
	IDirect3DIndexBuffer9 *indexBuffer[2];
	IDirect3DVertexBuffer9 *vertexBuffer;
	GfxWaterVertex *lockedData;
	tile_t tiles[256];
};

struct waterconfig_t
{
	int framerate;
	float waveDamping;
	float waveSeedHeight;
	float waveSeedRadius;
	float waveSeedDelay;
	float gridScale;
	float curlAmount;
	float curlMax;
	float curlReduce;
	float minShoreHeight;
	float foamAppear;
	float foamDisappear;
	float windAmount;
	float windMax;
	float windDir[3];
	float particleGravity;
	float particleLimit;
	float particleLength;
	float particleWidth;
};

struct WaterSimulationCmdSkin
{
	unsigned int startTile;
	unsigned int srcBuf;
	tilemesh_t *meshes[16];
};

struct WaterSimulationCmd
{
	WaterSimulationCmdUpdate update;
	WaterSimulationCmdSkin skin;
};

extern GfxWorld s_world;
extern unsigned int g_keepY__uint4[4];
extern unsigned int g_keepXZ__uint4[4];
extern unsigned int g_swizzleYBWD__uint4[4];
extern unsigned int g_swizzleXAZC__uint4[4];
unsigned int Com_GetBspVersion( void );
const void *Com_GetBspLump( LumpType type, unsigned int elemSize, unsigned int *count );
Material *R_GetBspMaterial( unsigned int materialIndex );


extern uint4 g_swizzleXAYA__uint4;
extern uint4 g_swizzleYABA__uint4;

const dvar_s *r_watersim_foamAppear = NULL;
const dvar_s *r_watersim_debug = NULL;
const dvar_s *r_watersim_curlMax = NULL;
const dvar_s *r_watersim_curlReduce = NULL;
const dvar_s *r_watersim_particleGravity = NULL;
const dvar_s *r_watersim_foamDisappear = NULL;
const dvar_s *r_watersim_particleLength = NULL;
const dvar_s *r_watersim_windAmount = NULL;
static unsigned int freeVertBlocks[WATERSIM_FREE_VERT_BLOCKS] = { 0 };
const dvar_s *r_watersim_windDir = NULL;
const dvar_s *r_watersim_enabled = NULL;
const dvar_s *r_watersim_curlAmount = NULL;
const dvar_s *r_watersim_waveSeedDelay = NULL;
static WaterSimulationCmd prevCmd = { 0 };
const dvar_s *r_watersim_minShoreHeight = NULL;
const dvar_s *r_watersim_particleLimit = NULL;
const dvar_s *r_watersim_particleWidth = NULL;
const dvar_s *r_watersim_windMax = NULL;
static unsigned int numFreeVertBlocks = 0;
const dvar_s *r_watersim_flatten = NULL;
const dvar_s *r_watersim_scroll = NULL;
// Dead-code reconstruction (not original source)
static float s_waterSimReserved[24] = { 0 };
waterconfig_t config = { 0 };
static bool buffersAllocated = false;
static bool waterSimInitialized = false;
int bulletsize = 0;
float bulletheight = 0.0f;
static fifo_t<meshExpire_t, 1024> expiredMeshes;
static __declspec(align(32)) waterdata_t data;

typedef float4 vector4;

static inline void Float4Load1( float4 &out, const float *p )
{
	out.v[0] = *p;
	out.v[1] = *p;
	out.v[2] = *p;
	out.v[3] = *p;
}

#define Float4Load4( out, p ) \
	do { \
		(out).v[0] = (p)[0]; \
		(out).v[1] = (p)[1]; \
		(out).v[2] = (p)[2]; \
		(out).v[3] = (p)[3]; \
	} while ( 0 )

static inline void Float4Zero( float4 &out )
{
	out.v[0] = 0.0f;
	out.v[1] = 0.0f;
	out.v[2] = 0.0f;
	out.v[3] = 0.0f;
}

static inline void Float4One( float4 &out )
{
	out.v[0] = 1.0f;
	out.v[1] = 1.0f;
	out.v[2] = 1.0f;
	out.v[3] = 1.0f;
}

#define Float4Splat( out, val ) \
	do { (out).v[0] = (val); (out).v[1] = (val); (out).v[2] = (val); (out).v[3] = (val); } while ( 0 )

static inline void Float4SplatY( float4 &out, const float4 &in )
{
	out.v[0] = in.v[1];
	out.v[1] = in.v[1];
	out.v[2] = in.v[1];
	out.v[3] = in.v[1];
}

#define Float4Project( out, in ) \
	do { float _invW = 1.0f / (in).v[3]; (out).v[0] = (in).v[0] * _invW; (out).v[1] = (in).v[1] * _invW; (out).v[2] = (in).v[2] * _invW; (out).v[3] = 1.0f; } while ( 0 )

#define Float4Add( out, a, b ) \
	do { \
		(out).v[0] = (a).v[0] + (b).v[0]; \
		(out).v[1] = (a).v[1] + (b).v[1]; \
		(out).v[2] = (a).v[2] + (b).v[2]; \
		(out).v[3] = (a).v[3] + (b).v[3]; \
	} while ( 0 )

#define Float4Sub( out, a, b ) \
	do { \
		(out).v[0] = (a).v[0] - (b).v[0]; \
		(out).v[1] = (a).v[1] - (b).v[1]; \
		(out).v[2] = (a).v[2] - (b).v[2]; \
		(out).v[3] = (a).v[3] - (b).v[3]; \
	} while ( 0 )

static inline void Float4Mul( float4 &out, const float4 &a, const float4 &b )
{
	out.v[0] = a.v[0] * b.v[0];
	out.v[1] = a.v[1] * b.v[1];
	out.v[2] = a.v[2] * b.v[2];
	out.v[3] = a.v[3] * b.v[3];
}

#define Float4Mad( out, a, b, c ) \
	do { \
		(out).v[0] = (a).v[0] * (b).v[0] + (c).v[0]; \
		(out).v[1] = (a).v[1] * (b).v[1] + (c).v[1]; \
		(out).v[2] = (a).v[2] * (b).v[2] + (c).v[2]; \
		(out).v[3] = (a).v[3] * (b).v[3] + (c).v[3]; \
	} while ( 0 )

#define Float4Scale( out, a, s ) \
	do { \
		(out).v[0] = (a).v[0] * (s); \
		(out).v[1] = (a).v[1] * (s); \
		(out).v[2] = (a).v[2] * (s); \
		(out).v[3] = (a).v[3] * (s); \
	} while ( 0 )

static inline void Float4And( float4 &out, const float4 &a, const float4 &b )
{
	out.u[0] = a.u[0] & b.u[0];
	out.u[1] = a.u[1] & b.u[1];
	out.u[2] = a.u[2] & b.u[2];
	out.u[3] = a.u[3] & b.u[3];
}

static inline void Float4AndNot( float4 &out, const float4 &a, const float4 &b )
{
	out.u[0] = a.u[0] & ~b.u[0];
	out.u[1] = a.u[1] & ~b.u[1];
	out.u[2] = a.u[2] & ~b.u[2];
	out.u[3] = a.u[3] & ~b.u[3];
}

static inline void Float4CompareLT( float4 &out, const float4 &a, const float4 &b )
{
	out.u[0] = (a.v[0] < b.v[0]) ? 0xFFFFFFFF : 0;
	out.u[1] = (a.v[1] < b.v[1]) ? 0xFFFFFFFF : 0;
	out.u[2] = (a.v[2] < b.v[2]) ? 0xFFFFFFFF : 0;
	out.u[3] = (a.v[3] < b.v[3]) ? 0xFFFFFFFF : 0;
}

static inline void Float4CompareGT( float4 &out, const float4 &a, const float4 &b )
{
	out.u[0] = (a.v[0] > b.v[0]) ? 0xFFFFFFFF : 0;
	out.u[1] = (a.v[1] > b.v[1]) ? 0xFFFFFFFF : 0;
	out.u[2] = (a.v[2] > b.v[2]) ? 0xFFFFFFFF : 0;
	out.u[3] = (a.v[3] > b.v[3]) ? 0xFFFFFFFF : 0;
}

#define Float4Max( out, a, b ) \
	do { \
		(out).v[0] = I_fsel( (a).v[0] - (b).v[0], (a).v[0], (b).v[0] ); \
		(out).v[1] = I_fsel( (a).v[1] - (b).v[1], (a).v[1], (b).v[1] ); \
		(out).v[2] = I_fsel( (a).v[2] - (b).v[2], (a).v[2], (b).v[2] ); \
		(out).v[3] = I_fsel( (a).v[3] - (b).v[3], (a).v[3], (b).v[3] ); \
	} while ( 0 )

#define Float4Min( out, a, b ) \
	do { \
		(out).v[0] = I_fsel( (b).v[0] - (a).v[0], (a).v[0], (b).v[0] ); \
		(out).v[1] = I_fsel( (b).v[1] - (a).v[1], (a).v[1], (b).v[1] ); \
		(out).v[2] = I_fsel( (b).v[2] - (a).v[2], (a).v[2], (b).v[2] ); \
		(out).v[3] = I_fsel( (b).v[3] - (a).v[3], (a).v[3], (b).v[3] ); \
	} while ( 0 )

static inline void Float4Dot3( float4 &out, const float4 &a, const float4 &b )
{
	float d = a.v[0] * b.v[0] + a.v[1] * b.v[1] + a.v[2] * b.v[2];
	out.v[0] = d;
	out.v[1] = d;
	out.v[2] = d;
	out.v[3] = d;
}

#define Float4Dot4( out, a, b ) \
	do { \
		(out).v[3] = (a).v[0] * (b).v[0] + (a).v[1] * (b).v[1] + (a).v[2] * (b).v[2] + (a).v[3] * (b).v[3]; \
		(out).v[0] = (out).v[3]; \
		(out).v[1] = (out).v[3]; \
		(out).v[2] = (out).v[3]; \
	} while ( 0 )

#define Float4Permute( out, a, b, perm ) \
	do \
	{ \
		unsigned char _tmp[32]; \
		memcpy( _tmp, &(a), 16 ); \
		memcpy( _tmp + 16, &(b), 16 ); \
		(out).unitVec[0].array[0] = _tmp[(unsigned char)((perm).u[0] >> 24)]; \
		(out).unitVec[0].array[1] = _tmp[(unsigned char)((perm).u[0] >> 16)]; \
		(out).unitVec[0].array[2] = _tmp[(unsigned char)((perm).u[0] >> 8)]; \
		(out).unitVec[0].array[3] = _tmp[(unsigned char)((perm).u[0])]; \
		(out).unitVec[1].array[0] = _tmp[(unsigned char)((perm).u[1] >> 24)]; \
		(out).unitVec[1].array[1] = _tmp[(unsigned char)((perm).u[1] >> 16)]; \
		(out).unitVec[1].array[2] = _tmp[(unsigned char)((perm).u[1] >> 8)]; \
		(out).unitVec[1].array[3] = _tmp[(unsigned char)((perm).u[1])]; \
		(out).unitVec[2].array[0] = _tmp[(unsigned char)((perm).u[2] >> 24)]; \
		(out).unitVec[2].array[1] = _tmp[(unsigned char)((perm).u[2] >> 16)]; \
		(out).unitVec[2].array[2] = _tmp[(unsigned char)((perm).u[2] >> 8)]; \
		(out).unitVec[2].array[3] = _tmp[(unsigned char)((perm).u[2])]; \
		(out).unitVec[3].array[0] = _tmp[(unsigned char)((perm).u[3] >> 24)]; \
		(out).unitVec[3].array[1] = _tmp[(unsigned char)((perm).u[3] >> 16)]; \
		(out).unitVec[3].array[2] = _tmp[(unsigned char)((perm).u[3] >> 8)]; \
		(out).unitVec[3].array[3] = _tmp[(unsigned char)((perm).u[3])]; \
	} while ( 0 )

/*
=============
R_WaterSimulationUpdateConfig
=============
*/
void R_WaterSimulationUpdateConfig()
{
	config.waveSeedDelay = r_watersim_waveSeedDelay->current.value;
	config.curlAmount = r_watersim_curlAmount->current.value;
	config.curlMax = r_watersim_curlMax->current.value;
	config.curlReduce = r_watersim_curlReduce->current.value;
	config.minShoreHeight = r_watersim_minShoreHeight->current.value;
	config.foamAppear = r_watersim_foamAppear->current.value;
	config.foamDisappear = r_watersim_foamDisappear->current.value;
	config.windAmount = r_watersim_windAmount->current.value;
	config.windMax = r_watersim_windMax->current.value;
	config.particleGravity = r_watersim_particleGravity->current.value;
	config.particleLimit = r_watersim_particleLimit->current.value;
	config.particleLength = r_watersim_particleLength->current.value;
	config.particleWidth = r_watersim_particleWidth->current.value;
	config.windDir[0] = cosf( r_watersim_windDir->current.value * (3.14159265358979323846f / 180.0f) );
	config.windDir[1] = 0.0f;
	config.windDir[2] = sinf( r_watersim_windDir->current.value * (3.14159265358979323846f / 180.0f) );
}

/*
=============
ConvertWorldToGrid
=============
*/
bool ConvertWorldToGrid( const float *worldPos, int &u, int &v )
{
	u = (int)(worldPos[0] / config.gridScale) - data.gridX;
	v = (int)(worldPos[1] / config.gridScale) - data.gridY;
	if ( abs( u ) >= WATERSIM_GRID_HALF || abs( v ) >= WATERSIM_GRID_HALF )
		return false;
	u = (data.centerU + u) & WATERSIM_GRID_MASK;
	v = (data.centerV + v) & WATERSIM_GRID_MASK;
	return true;
}

// Dead-code reconstruction (not original source)
extern const float s_waterGridInvTileSize = 1.0f / 16.0f;
extern const float s_waterGridInvMapSize = 1.0f / 256.0f;

/*
=============
R_WaterSimulationResetEyeHeight
=============
*/
// Dead-code reconstruction (not original source)
void R_WaterSimulationResetEyeHeight( void )
{
	data.localEyeHeight = -32768.0f;
}

/*
=============
R_WaterSimulationFillTile
=============
*/
bool R_WaterSimulationFillTile( tile_t &tile )
{
	ComWaterCell defaultCell;
	defaultCell.waterheight = WATERSIM_DEFAULT_HEIGHT;
	defaultCell.flooroffset = 0;
	defaultCell.shoredist = 0;
	defaultCell.color[0] = 0xFF;
	defaultCell.color[1] = 0xFF;
	defaultCell.color[2] = 0xFF;
	defaultCell.color[3] = 0xFF;

	ComWaterCell *cells[4];
	cells[0] = &defaultCell;
	cells[1] = &defaultCell;
	cells[2] = &defaultCell;
	cells[3] = &defaultCell;
	bool valid = false;

	float4 zero = { { 0.0f, 0.0f, 0.0f, 0.0f } };

	for ( int ty = 0; ty < 16; ++ty )
	{
		short *p_waterheight = data.waterheight.AddrModify( tile.srcU, tile.srcV + ty );
		char *p_flooroffset = data.flooroffset.AddrModify( tile.srcU, tile.srcV + ty );
		char *p_shoredist = data.shoredist.AddrModify( tile.srcU, tile.srcV + ty );
		GfxColor *p_colors = data.colors.AddrModify( tile.srcU, tile.srcV + ty );
		float4 *p_buf0 = data.buffer[0].AddrModify( tile.srcU, tile.srcV + ty );
		float4 *p_buf1 = data.buffer[1].AddrModify( tile.srcU, tile.srcV + ty );

		for ( int tx = 0; tx < 16; ++tx )
		{
			float f1_x = tx * (1.0f / 16.0f);
			float f0_x = 1.0f - f1_x;
			float f1_y = ty * (1.0f / 16.0f);
			float f0_y = 1.0f - f1_y;

			float w00 = f0_y * f0_x;
			float w10 = f0_y * f1_x;
			float w01 = f0_x * f1_y;
			float w11 = f1_y * f1_x;

			ComWaterCell cell;
			cell.waterheight = (short)(w00 * cells[0]->waterheight + w10 * cells[1]->waterheight + w01 * cells[2]->waterheight + w11 * cells[3]->waterheight);
			cell.flooroffset = (char)(w00 * cells[0]->flooroffset + w10 * cells[1]->flooroffset + w01 * cells[2]->flooroffset + w11 * cells[3]->flooroffset);
			cell.shoredist = (unsigned char)(w00 * cells[0]->shoredist + w10 * cells[1]->shoredist + w01 * cells[2]->shoredist + w11 * cells[3]->shoredist);
			cell.color[0] = (unsigned char)(w00 * cells[0]->color[0] + w10 * cells[1]->color[0] + w01 * cells[2]->color[0] + w11 * cells[3]->color[0]);
			cell.color[1] = (unsigned char)(w00 * cells[0]->color[1] + w10 * cells[1]->color[1] + w01 * cells[2]->color[1] + w11 * cells[3]->color[1]);
			cell.color[2] = (unsigned char)(w00 * cells[0]->color[2] + w10 * cells[1]->color[2] + w01 * cells[2]->color[2] + w11 * cells[3]->color[2]);
			cell.color[3] = (unsigned char)(w00 * cells[0]->color[3] + w10 * cells[1]->color[3] + w01 * cells[2]->color[3] + w11 * cells[3]->color[3]);

			if ( tx == 0 && ty == 0 )
			{
				float fz = floorf( (float)cell.waterheight / config.gridScale );
				tile.worldZ = (short)(int)fz;
			}

			*p_waterheight = cell.waterheight;
			*p_flooroffset = (char)(int)I_fclamp( (float)cell.flooroffset / config.gridScale, 0.0f, 255.0f );
			*p_shoredist = (char)(int)I_fclamp( (float)(cell.shoredist * 16) * config.gridScale, 0.0f, 255.0f );

			if ( p_buf0->v[1] < (float)*p_flooroffset || p_buf1->v[1] < (float)*p_flooroffset )
			{
				*p_buf0 = zero;
				*p_buf1 = zero;
			}

			++p_waterheight;
			p_colors->packed = *(unsigned int *)cell.color;
			++p_colors;
			++p_flooroffset;
			++p_shoredist;
			++p_buf0;
			++p_buf1;
		}
	}

	tile.minMax[0][0] = (tile.worldX - 8) * config.gridScale;
	tile.minMax[0][1] = (tile.worldY - 8) * config.gridScale;
	tile.minMax[0][2] = (tile.worldZ - 8) * config.gridScale;
	tile.minMax[1][0] = (tile.worldX + 24) * config.gridScale;
	tile.minMax[1][1] = (tile.worldY + 24) * config.gridScale;
	tile.minMax[1][2] = (tile.worldZ + 24) * config.gridScale;

	return valid;
}

/*
=============
R_WaterSimulationUpdateFrame
=============
*/
void R_WaterSimulationUpdateFrame( const WaterSimulationCmd *cmd )
{
	channel_t<float4> &pos = data.buffer[cmd->update.destBuf];
	channel_t<float4> &old_pos = data.buffer[cmd->update.srcBuf];

	__declspec(align(16)) float windDirArray[4];
	Vec3Copy( config.windDir, windDirArray );
	windDirArray[1] = -0.1f;

	vector4 zero;
	Float4Zero( zero );
	vector4 one;
	Float4One( one );
	vector4 damping;
	Float4Splat( damping, 1.0f - 1.0f / config.waveDamping );
	vector4 heightoffset;
	Float4Load1( heightoffset, &config.minShoreHeight );
	vector4 breakamount;
	Float4Load1( breakamount, &config.curlAmount );
	vector4 foamamount;
	Float4Load1( foamamount, &config.foamAppear );
	if ( r_watersim_flatten->current.enabled )
		Float4Zero( damping );

	vector4 keepY = *(const float4 *)g_keepY__uint4;
	vector4 keepXZ = *(const float4 *)g_keepXZ__uint4;
	vector4 swizzleYBWD = *(const float4 *)g_swizzleYBWD__uint4;
	vector4 swizzleXAZC = *(const float4 *)g_swizzleXAZC__uint4;
	vector4 swizzleXAYA = *(const float4 *)g_swizzleXAYA__uint4;
	vector4 swizzleYABA = *(const float4 *)g_swizzleYABA__uint4;

	Vec3Normalize( windDirArray );
	Vec3Negate( windDirArray, windDirArray );
	vector4 winddir;
	Float4Load4( winddir, windDirArray );

	vector4 windamount;
	Float4Load1( windamount, &config.windAmount );

	int endv = cmd->update.startTile + 16;
	for ( int v = cmd->update.startTile; v < endv; ++v )
	{
		float4 *__restrict p_pos = pos.Cache( v & 255, true, false );
		const float4 *__restrict p_old_pos0 = old_pos.Cache( (v - 1) & 255, false, false );
		const float4 *__restrict p_old_pos1 = old_pos.Cache( v & 255, false, false );
		const float4 *__restrict p_old_pos2 = old_pos.Cache( (v + 1) & 255, false, false );
		const short *__restrict p_waterheight = data.waterheight.Cache( v & 255, false, false );
		const char *__restrict p_flooroffset = data.flooroffset.Cache( v & 255, false, false );
		const char *__restrict p_shoredist = data.shoredist.Cache( v & 255, false, false );

		p_pos -= 256;
		p_old_pos0 -= 256;
		p_old_pos1 -= 256;
		p_old_pos2 -= 256;
		p_waterheight -= 256;
		p_flooroffset -= 256;
		p_shoredist -= 256;

		for ( int u = 0; u < 256; ++u, ++p_pos, ++p_old_pos0, ++p_old_pos1, ++p_old_pos2, ++p_waterheight, ++p_flooroffset, ++p_shoredist )
		{
			int uvAdjust = 128;
			int realU = ((u - data.centerU + uvAdjust) & 255) - uvAdjust;
			int realV = ((v - data.centerV + uvAdjust) & 255) - uvAdjust;

			vector4 old0 = p_old_pos1[255];
			vector4 old1 = p_old_pos1[257];
			vector4 old2 = p_old_pos0[256];
			vector4 old3 = p_old_pos2[256];
			vector4 oldc = p_old_pos1[256];
			vector4 veryoldc = p_pos[256];

			__declspec(align(16)) float heightdata[4];
			heightdata[3] = (float)p_shoredist[256];

			_mm_prefetch( (const char *)(p_old_pos0 + 256) + 4608, _MM_HINT_T0 );
			_mm_prefetch( (const char *)(p_pos + 256) + 512, _MM_HINT_T0 );
			_mm_prefetch( (const char *)(p_waterheight + 256) + 512, _MM_HINT_T0 );
			_mm_prefetch( (const char *)(p_flooroffset + 256) + 512, _MM_HINT_T0 );
			_mm_prefetch( (const char *)(p_shoredist + 256) + 512, _MM_HINT_T0 );

			vector4 total;
			Float4Add( total, old0, old1 );
			Float4Add( total, total, old2 );
			Float4Add( total, total, old3 );
			Float4Scale( total, total, 0.5 );
			Float4Sub( total, total, veryoldc );
			Float4Mul( total, total, damping );

			vector4 d0, d1, normal;
			Float4Sub( d0, old1, old0 );
			Float4Sub( d1, old3, old2 );
			Float4Permute( normal, d0, d1, swizzleYABA );
			Float4Permute( normal, normal, one, swizzleXAZC );
			normal.v[0] *= -0.5;
			normal.v[1] *= one.v[1];
			normal.v[2] *= -0.5;
			normal.v[3] *= 0.0;

			vector4 avg;
			Float4Add( avg, old0, old1 );
			Float4Add( avg, avg, old2 );
			Float4Add( avg, avg, old3 );
			Float4Scale( avg, avg, 0.25 );

			vector4 diff;
			Float4Sub( diff, total, avg );
			Float4Dot3( diff, diff, diff );
			if ( diff.v[0] > config.curlMax )
				Float4Scale( total, total, config.curlReduce );

			vector4 windadd;
			Float4Dot3( windadd, normal, winddir );
			Float4Mul( windadd, windadd, windamount );

			if ( I_fabs( total.v[1] ) < config.windMax )
			{
				float dotPos = realU * windDirArray[0] + realV * windDirArray[1];
				if ( dotPos > 0.0f )
				{
					Float4And( windadd, windadd, keepY );
					Float4Sub( total, total, windadd );
				}
			}

			vector4 shoreSum, t;
			Float4Load1( shoreSum, &heightdata[3] );
			Float4Add( shoreSum, heightoffset, shoreSum );
			Float4CompareGT( t, zero, shoreSum );
			Float4SplatY( t, t );
			Float4And( total, total, t );

			vector4 clampedY;
			Float4SplatY( t, total );
			Float4Max( clampedY, t, one );

			vector4 curl;
			Float4Sub( curl, oldc, veryoldc );
			Float4Mul( curl, curl, breakamount );
			curl.v[3] = clampedY.v[3];
			Float4Project( curl, curl );
			Float4SplatY( curl, curl );

			Float4CompareGT( t, total, zero );
			Float4SplatY( t, t );
			Float4And( curl, curl, t );

			vector4 tiltx, tiltz;
			Float4Sub( tiltx, old0, old1 );
			Float4Sub( tiltz, old2, old3 );
			Float4Permute( t, tiltx, tiltz, swizzleYBWD );
			Float4Permute( t, t, zero, swizzleXAYA );

			Float4Mad( total, curl, t, total );

			vector4 d;
			Float4Sub( d, total, oldc );
			Float4AndNot( d, d, keepY );
			d.v[3] = clampedY.v[3];
			Float4Project( d, d );
			Float4And( d, d, keepXZ );

			vector4 foamadd, foamvec;
			Float4Dot4( foamadd, d, d );
			Float4Mul( foamadd, foamadd, foamamount );
			Float4Add( foamvec, foamadd, oldc );
			float foamfade = 1.0f - config.foamDisappear;
			foamvec.v[0] = I_fmin( foamvec.v[0] * foamfade, one.v[0] );
			foamvec.v[1] = I_fmin( foamvec.v[1] * foamfade, one.v[1] );
			foamvec.v[2] = I_fmin( foamvec.v[2] * foamfade, one.v[2] );
			foamvec.v[3] = I_fmin( foamvec.v[3] * foamfade, one.v[3] );
			total.v[3] = foamvec.v[3];

			p_pos[256] = total;
		}
	}
}

/*
=============
ExpireAllMeshes
=============
*/
void ExpireAllMeshes( tile_t &tile )
{
	while ( tile.meshes.used() )
	{
		meshExpire_t expire;
		expire.framesLeft = 3;
		expire.baseVertex = tile.meshes.data[tile.meshes.head].baseVertex;
		expiredMeshes.add( expire );
		tile.meshes.head = tile.meshes.next( tile.meshes.head );
	}
}

/*
=============
R_WaterSimulationTeleport
=============
*/
void R_WaterSimulationTeleport( int posX, int posY )
{
	data.gridX = posX;
	data.gridY = posY;
	data.centerU = 128;
	data.centerV = 128;
	data.frame = 15;

	for ( unsigned int ty = 0; ty < 16; ++ty )
	{
		for ( unsigned int tx = 0; tx < 16; ++tx )
		{
			unsigned int tileNum = ty * 16 + tx;
			data.tiles[tileNum].occupied = false;
			data.tiles[tileNum].lastUpdateTime = tileNum / 16;
			data.tiles[tileNum].srcU = tx * 16;
			data.tiles[tileNum].srcV = ty * 16;
			data.tiles[tileNum].worldX = data.gridX + tx * 16 - 128;
			data.tiles[tileNum].worldY = data.gridY + ty * 16 - 128;
			data.tiles[tileNum].worldZ = 0;
			ExpireAllMeshes( data.tiles[tileNum] );
		}
	}
}

/*
=============
R_WaterSimulationTrackView
=============
*/
void R_WaterSimulationTrackView( const float *eyePos )
{
	double tileWorldSize = config.gridScale * 16.0;
	int newTileX = (int)(eyePos[0] / tileWorldSize);
	int newTileY = (int)(eyePos[1] / tileWorldSize);
	int dx = data.gridX / 16 - newTileX;
	int dy = data.gridY / 16 - newTileY;

	if ( abs( dx ) >= 16 || abs( dy ) >= 16 )
	{
		R_WaterSimulationTeleport( newTileX * 16, newTileY * 16 );
		for ( unsigned int i = 0; i < 256; ++i )
			data.tiles[i].occupied = R_WaterSimulationFillTile( data.tiles[i] );
	}
	else
	{
		data.localEyeHeight = (float)(data.localEyeHeight * 7.0 * 0.125 + 0.125);
		data.localSurfaceDistance = data.localEyeHeight - eyePos[2];
		float speed = I_fclamp( (float)(Vec3Distance( eyePos, data.oldEyePos ) / (tileWorldSize * 0.0625)), 0.0f, 1.0f );
		float t = powf( 1.0f - speed, 0.5f );
		data.speedScale = (float)(t * 0.03125 + data.speedScale * 31.0 * 0.03125);
		data.oldEyePos[0] = eyePos[0];
		data.oldEyePos[1] = eyePos[1];
		data.oldEyePos[2] = eyePos[2];

		if ( dx || dy )
		{
			int shiftX = dx * 16;
			int shiftY = dy * 16;
			data.gridY -= shiftY;
			data.gridX -= shiftX;
			data.centerU -= shiftX;
			data.centerV -= shiftY;
			data.centerU &= 255;
			data.centerV &= 255;

			for ( unsigned int ty = 0; ty < 16; ++ty )
			{
				for ( unsigned int tx = 0; tx < 16; ++tx )
				{
					tile_t &tile = data.tiles[ty * 16 + tx];
					int wx = tile.worldX;
					int wy = tile.worldY;
					int newX = wx;
					int newY = wy;

					if ( wx < data.gridX - 128 )
						newX = wx + 256;
					if ( wy < data.gridY - 128 )
						newY = wy + 256;
					if ( wx >= data.gridX + 128 )
						newX = wx - 256;
					if ( wy >= data.gridY + 128 )
						newY = wy - 256;

					if ( newX != wx || newY != wy )
					{
						tile.worldX = newX;
						tile.worldY = newY;
						ExpireAllMeshes( tile );
						tile.occupied = R_WaterSimulationFillTile( tile );
					}
				}
			}
		}
	}
}

/*
=============
R_WaterSimulationRestart
=============
*/
void R_WaterSimulationRestart( void )
{
	data.waveTimeleft = 0.0f;
	data.localSurfaceDistance = 0.0f;
	data.timeDelta = 0;
	data.enabled = true;
	data.localEyeHeight = -32768.0f;
	data.speedScale = 1.0f;
	data.oldEyePos[0] = 0.0f;
	data.oldEyePos[1] = 0.0f;
	data.oldEyePos[2] = 0.0f;

	tile_t *tile = data.tiles;
	for ( int i = 0; i < 256; ++i )
		ExpireAllMeshes( *tile++ );

	memset( &prevCmd, 0, sizeof( prevCmd ) );
	R_WaterSimulationTeleport( WATERSIM_TELEPORT_UNINIT, WATERSIM_TELEPORT_UNINIT );
}

/*
=============
R_InitWaterSimulationBuffers
=============
*/
void R_InitWaterSimulationBuffers( void )
{
	if ( !buffersAllocated )
	{
		data.buffer[0].Alloc();
		data.buffer[1].Alloc();
		data.waterheight.Alloc();
		data.flooroffset.Alloc();
		data.shoredist.Alloc();
		data.colors.Alloc();
		buffersAllocated = true;
	}
}

/*
=============
R_FreeWaterSimulationBuffers
=============
*/
static void R_FreeWaterSimulationBuffers( void )
{
	if ( buffersAllocated )
	{
		data.waterheight.Free();
		data.flooroffset.Free();
		data.shoredist.Free();
		data.colors.Free();
		data.buffer[1].Free();
		data.buffer[0].Free();
		buffersAllocated = false;
	}
}

/*
=============
R_SaveWaterSimulation
=============
*/
void R_SaveWaterSimulation( void )
{
	s_world.waterDirection = 0.0f;
	s_world.waterBuffers[0].buffer = NULL;
	s_world.waterBuffers[0].bufferSize = 0;
	s_world.waterBuffers[1].buffer = NULL;
	s_world.waterBuffers[1].bufferSize = 0;
	s_world.waterMaterial = NULL;

	if ( Com_GetBspVersion() >= WATERSIM_BSP_VERSION_WATER )
	{
		unsigned int count;
		const DiskWaterHeader *header = (const DiskWaterHeader *)Com_GetBspLump( LUMP_WATERHEADER, sizeof( DiskWaterHeader ), &count );
		if ( header->materialIndex != WATERSIM_INVALID_MATERIAL )
			s_world.waterMaterial = R_GetBspMaterial( header->materialIndex );
	}

	if ( r_watersim_windDir )
		s_world.waterDirection = r_watersim_windDir->current.value;

	for ( int i = 0; i < 2; ++i )
	{
		s_world.waterBuffers[i].bufferSize = data.buffer[i].bufferSize;
		if ( !s_world.waterBuffers[i].bufferSize )
		{
			s_world.waterBuffers[i].buffer = NULL;
		}
		else
		{
			s_world.waterBuffers[i].buffer = (vec4_t *)Z_MallocInternal( s_world.waterBuffers[i].bufferSize );
			memcpy( s_world.waterBuffers[i].buffer, data.buffer[i].v, s_world.waterBuffers[i].bufferSize );
		}
	}

	R_FreeWaterSimulationBuffers();
}

/*
=============
R_WaterSimulationSimpleDisplace
=============
*/
void R_WaterSimulationSimpleDisplace( const float *hitpos, float radius, float height )
{
	if ( data.enabled )
		return;

	int size = (int)(radius / config.gridScale);
	height /= config.gridScale;

	int sx, sy;
	if ( !ConvertWorldToGrid( hitpos, sx, sy ) )
		return;

	for ( int v = 0; v < size; ++v )
	{
		float dy = (float)((double)v - (float)size * 0.5);
		int y = sy - size / 2 + v;

		for ( int u = 0; u < size; ++u )
		{
			int x = sx - size / 2 + u;
			float dx = (float)((double)u - (float)size * 0.5);
			float dist = sqrtf( (float)((double)dx * dx + (double)dy * dy) );
			float scale = 1.0f - dist / (float)size;
			if ( scale < 0.0f )
				scale = 0.0f;

			if ( x >= 1 && y >= 1 && x < 255 && y < 255 )
			{
				int bufIdx = ~(data.frame >> 4) & 1;
				if ( y > (int)((data.frame & 15) * 16) )
					bufIdx ^= 1;
				float4 *p = data.buffer[bufIdx].AddrModify( x, y );
				p->v[1] += scale * (scale * height);
			}
		}
	}
}

bool s_waterSimCheats = true;

static unsigned short tessTable_0000[] = { 0, 3, 1, 1, 3, 4, 1, 4, 2, 2, 4, 5, 3, 6, 4, 4, 6, 7, 4, 7, 5, 5, 7, 8, 0xFFFF };
static unsigned short tessTable_0001[] = { 0, 3, 1, 1, 3, 4, 1, 4, 2, 2, 4, 5, 3, 6, 4, 4, 5, 8, 4, 8, 5, 0xFFFF };
static unsigned short tessTable_0010[] = { 0, 3, 4, 0, 4, 2, 2, 4, 5, 3, 6, 4, 4, 6, 7, 4, 7, 5, 5, 7, 8, 0xFFFF };
static unsigned short tessTable_0011[] = { 0, 3, 2, 2, 3, 5, 3, 6, 5, 5, 6, 8, 0xFFFF };
static unsigned short tessTable_0100[] = { 0, 3, 1, 1, 3, 4, 1, 4, 2, 2, 4, 8, 3, 6, 4, 4, 6, 7, 4, 7, 8, 0xFFFF };
static unsigned short tessTable_0101[] = { 0, 3, 1, 1, 3, 8, 1, 8, 2, 3, 6, 8, 0xFFFF };
static unsigned short tessTable_0110[] = { 0, 3, 2, 3, 7, 2, 3, 6, 7, 2, 7, 8, 0xFFFF };
static unsigned short tessTable_0111[] = { 0, 3, 2, 2, 3, 8, 3, 6, 8, 0xFFFF };
static unsigned short tessTable_1000[] = { 0, 6, 4, 0, 4, 1, 1, 4, 2, 2, 4, 5, 4, 6, 7, 4, 7, 5, 5, 7, 8, 0xFFFF };
static unsigned short tessTable_1001[] = { 0, 6, 1, 1, 5, 2, 1, 6, 5, 5, 6, 8, 0xFFFF };
static unsigned short tessTable_1010[] = { 0, 5, 2, 0, 7, 5, 0, 6, 7, 5, 7, 8, 0xFFFF };
static unsigned short tessTable_1011[] = { 0, 5, 2, 0, 6, 5, 5, 6, 8, 0xFFFF };
static unsigned short tessTable_1100[] = { 0, 6, 1, 1, 6, 7, 1, 7, 2, 2, 7, 8, 0xFFFF };
static unsigned short tessTable_1101[] = { 0, 6, 1, 1, 6, 8, 1, 8, 2, 0xFFFF };
static unsigned short tessTable_1110[] = { 0, 7, 2, 0, 6, 7, 2, 7, 8, 0xFFFF };
static unsigned short tessTable_1111[] = { 0, 6, 2, 2, 6, 8, 0xFFFF };

static unsigned short *tessTable[16] =
{
	tessTable_0000, tessTable_0001, tessTable_0010, tessTable_0011,
	tessTable_0100, tessTable_0101, tessTable_0110, tessTable_0111,
	tessTable_1000, tessTable_1001, tessTable_1010, tessTable_1011,
	tessTable_1100, tessTable_1101, tessTable_1110, tessTable_1111,
};

int explodesize = 3;
float explodeheight = 3.0f;
int debrissize = 1;
float debrisheight = 1.0f;
int plopsize = 4;
float plopheight = 4.0f;

static int water_rand_seed = 3;

uint4 g_swizzleXAYA__uint4 = { 0x00010203, 0x10111213, 0x04050607, 0x10111213 };
uint4 g_swizzleYABA__uint4 = { 0x04050607, 0x10111213, 0x14151617, 0x10111213 };

/*
=============
R_WaterSimulationApplyWaveSeed
=============
*/
void R_WaterSimulationApplyWaveSeed( void )
{
	data.waveTimeleft -= 1000.0f / 60.0f;
	if ( data.waveTimeleft < 0.0f )
	{
		data.waveTimeleft += config.waveSeedDelay;
		int dx, dy;
		int tries = 100;
		do
		{
			water_rand_seed = WATERSIM_LCG_MULT * water_rand_seed + WATERSIM_LCG_INC;
			dx = (((water_rand_seed >> 16) & 0x7FFF) % 256) - 128;
			water_rand_seed = WATERSIM_LCG_MULT * water_rand_seed + WATERSIM_LCG_INC;
			dy = (((water_rand_seed >> 16) & 0x7FFF) % 256) - 128;
		}
		while ( tries-- && dx * dx + dy * dy < 128 * 128 );

		float v[3];
		v[0] = (float)(dx + data.gridX) * config.gridScale;
		v[1] = (float)(dy + data.gridY) * config.gridScale;
		v[2] = 0.0f;
		R_WaterSimulationSimpleDisplace( v, config.waveSeedRadius, -config.waveSeedHeight );
	}
}

/*
=============
R_InitWaterSimulation
=============
*/
void R_InitWaterSimulation( void )
{
	if ( waterSimInitialized )
	{
		R_WaterSimulationRestart();
		return;
	}

	waterSimInitialized = true;
	unsigned short flags = WATERSIM_DVAR_FLAGS_BASE;
	r_watersim_enabled = Dvar_RegisterBool( "r_watersim_enabled", true, WATERSIM_DVAR_FLAGS_ENABLED, "Enables dynamic water simulation" );
	if ( s_waterSimCheats )
		flags = WATERSIM_DVAR_FLAGS_CHEAT;
	r_watersim_debug = Dvar_RegisterBool( "r_watersim_debug", false, flags, "Enables bullet debug markers" );
	r_watersim_flatten = Dvar_RegisterBool( "r_watersim_flatten", false, flags, "Flattens the water surface out" );
	r_watersim_waveSeedDelay = Dvar_RegisterFloat( "r_watersim_waveSeedDelay", 500.0f, 1.0f, 50000.0f, flags, "Time between seeding a new wave (ms)" );
	r_watersim_curlAmount = Dvar_RegisterFloat( "r_watersim_curlAmount", 0.5f, 0.0f, 1.0f, flags, "Amount of curl applied" );
	r_watersim_curlMax = Dvar_RegisterFloat( "r_watersim_curlMax", 0.4f, 0.0f, 8.0f, flags, "Maximum curl limit" );
	r_watersim_curlReduce = Dvar_RegisterFloat( "r_watersim_curlReduce", 0.95f, 0.0f, 1.0f, flags, "Amount curl gets reduced by when over limit" );
	r_watersim_minShoreHeight = Dvar_RegisterFloat( "r_watersim_minShoreHeight", 0.04f, -5.0f, 5.0f, flags, "Allows water to lap over the shoreline edge" );
	r_watersim_foamAppear = Dvar_RegisterFloat( "r_watersim_foamAppear", 20.0f, 0.0f, 20.0f, flags, "Rate foam appears at" );
	r_watersim_foamDisappear = Dvar_RegisterFloat( "r_watersim_foamDisappear", 0.78f, 0.0f, 1.0f, flags, "Rate foam disappears at" );
	r_watersim_windAmount = Dvar_RegisterFloat( "r_watersim_windAmount", 0.02f, 0.0f, 0.2f, flags, "Amount of wind applied" );
	r_watersim_windDir = Dvar_RegisterFloat( "r_watersim_windDir", 45.0f, 0.0f, 360.0f, flags, "Wind direction (degrees)" );
	r_watersim_windMax = Dvar_RegisterFloat( "r_watersim_windMax", 0.4f, 0.0f, 4.0f, flags, "Maximum wind limit" );
	r_watersim_particleGravity = Dvar_RegisterFloat( "r_watersim_particleGravity", 0.03f, 0.0f, 0.5f, flags, "Particle gravity" );
	r_watersim_particleLimit = Dvar_RegisterFloat( "r_watersim_particleLimit", 2.5f, 0.0f, 10.0f, flags, "Limit at which particles get spawned" );
	r_watersim_particleLength = Dvar_RegisterFloat( "r_watersim_particleLength", 0.03f, 0.0f, 0.5f, flags, "Length of each particle" );
	r_watersim_particleWidth = Dvar_RegisterFloat( "r_watersim_particleWidth", 2.0f, 0.0f, 8.0f, flags, "Width of each particle" );
	r_watersim_scroll = Dvar_RegisterVec2( "r_watersim_scroll", 0.0f, 0.0f, -10.0f, 10.0f, flags, "XY coords to scroll water in" );

	config.gridScale = 25.0f;
	config.waveSeedHeight = 25.0f;
	config.waveSeedRadius = 125.0f;
	config.waveDamping = 64.0f;

	data.buffer[0].Clear();
	data.buffer[1].Clear();
	data.waterheight.Clear();
	data.flooroffset.Clear();
	data.shoredist.Clear();
	data.colors.Clear();

	expiredMeshes.clear();
	unsigned int i;
	for ( i = 0; i < WATERSIM_FREE_VERT_BLOCKS; ++i )
		freeVertBlocks[i] = i * data.tileVertCount;
	numFreeVertBlocks = i;

	R_WaterSimulationRestart();
}

/*
=============
R_WaterSimPrime
=============
*/
void R_WaterSimPrime( const float *eyePos )
{
	R_WaterSimulationTrackView( eyePos );
	R_WaterSimulationUpdateConfig();
	data.enabled = false;
	Com_Printf( CON_CHANNEL_DONT_FILTER, "Priming water: " );

	WaterSimulationCmd cmd;
	cmd.update.srcBuf = 0;
	cmd.update.destBuf = 1;

	for ( int i = 0; i < WATERSIM_PRIME_ITERATIONS; ++i )
	{
		for ( int j = 0; j < WATERSIM_GRID_DIM; j += WATERSIM_TILE_DIM )
		{
			cmd.update.startTile = j;
			R_WaterSimulationApplyWaveSeed();
			R_WaterSimulationUpdateFrame( &cmd );
			data.buffer[0].Flush();
			data.buffer[1].Flush();
			data.waterheight.Flush();
			data.flooroffset.Flush();
			data.shoredist.Flush();
			data.colors.Flush();
		}
		cmd.update.srcBuf ^= 1;
		cmd.update.destBuf ^= 1;
		if ( !(i % 10) )
			Com_Printf( CON_CHANNEL_DONT_FILTER, "." );
	}
	Com_Printf( CON_CHANNEL_DONT_FILTER, " finished\n" );
}
