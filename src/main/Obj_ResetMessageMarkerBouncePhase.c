#include "types.h"
extern struct { u16 a; u16 b; } gObjTimedTextPauseEntryIndex;
void Obj_ResetMessageMarkerBouncePhase(void)
{
    gObjTimedTextPauseEntryIndex.b = 0;
}
