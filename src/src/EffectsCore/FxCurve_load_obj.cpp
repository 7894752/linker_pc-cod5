/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <string.h>
#include "fx_curve.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"

const FxCurve *FxCurve_AllocAndCreateWithKeys( const float *keyArray, int dimensionCount, int keyCount )
{
	int keySize;
	bool addFirstKey;
	bool addLastKey;
	int createdKeyCount;
	FxCurve *curve;
	int keyIndex;

	assert( keyArray );
	assert( keyCount > 0 );
	assert( dimensionCount > 0 );

	keySize = dimensionCount + 1;
	addFirstKey = keyArray[0] != 0.0f;
	addLastKey = keyArray[keySize * (keyCount - 1)] != 1.0f;
	createdKeyCount = keyCount + (addLastKey ? 1 : 0) + (addFirstKey ? 1 : 0);

	curve = (FxCurve *)Hunk_AllocAlignInternal( 4 * keySize * createdKeyCount + 8, 4 );
	curve->dimensionCount = dimensionCount;
	keyIndex = 0;

	if ( addFirstKey )
	{
		curve->keys[0] = 0.0f;
		for ( int dimIndex = 0; dimIndex != dimensionCount; ++dimIndex )
			curve->keys[dimIndex + 1] = keyArray[dimIndex + 1];
		keyIndex = 1;
	}

	memcpy( &curve->keys[keySize * keyIndex], keyArray, 4 * keyCount * keySize );
	keyIndex += keyCount;

	if ( addLastKey )
	{
		curve->keys[keySize * keyIndex] = 1.0f;
		for ( int dimIndex = 0; dimIndex != dimensionCount; ++dimIndex )
			curve->keys[keySize * keyIndex + 1 + dimIndex] = keyArray[dimIndex + 1];
	}

	curve->keyCount = keyCount;
	return curve;
}
