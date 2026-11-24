#include "types.h"
typedef struct { u8 pad[0x40]; u16 key; u8 pad2[2]; s32 f44; u8 cacheValid : 1; } S;
void Curve_InitAttachedPositionState(S *state, u16 key)
{
    state->f44 = -1;
    state->key = key;
    state->cacheValid = 0;
}
