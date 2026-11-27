#include "types.h"

typedef struct { u8 pad[0x1084]; s32 n; u32 e[1][2]; } L;

u32 *Battle_GetAiPositionCandidate(L *l, s32 i)
{
    if (l->n <= i) {
        return 0;
    }
    return l->e[i];
}
