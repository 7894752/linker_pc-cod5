/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "fx_curve.h"
#include "../universal/assertive.h"

void FxCurveIterator_Create( FxCurveIterator *createe, const FxCurve *master )
{
	assert( createe );
	assert( master );
	createe->master = master;
	createe->currentKeyIndex = 0;
}

void FxCurveIterator_Release( FxCurveIterator *releasee )
{
	assert( releasee );
	releasee->master = 0;
}

int marker_FxCurve;
