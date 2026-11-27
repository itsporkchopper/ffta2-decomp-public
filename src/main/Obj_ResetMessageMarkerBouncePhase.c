#include "types.h"
extern struct { u16 a; u16 b; } data_021299e0;
void Obj_ResetMessageMarkerBouncePhase(void)
{
    data_021299e0.b = 0;
}
