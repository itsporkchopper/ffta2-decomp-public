#include "types.h"
typedef struct { u32 pad; u8 b4; } G;
extern G gBattleControl;
#pragma opt_propagation off
void Battle_ReleaseContextCreationGate(u32 a)
{
    u32 v = 1; gBattleControl.b4 = v; if (a != 0) { gBattleControl.b4 = (v & 0xff) | 2; }
}
