#include "types.h"

typedef struct { u8 pad[0x1084]; u32 n; u32 e[1][2]; } L;

u32 *Battle_AllocateAiPositionCandidate(L *l)
{
    u32 n = l->n;
    if (n >= 0x200) {
        return 0;
    }
    l->n = n + 1;
    return l->e[n];
}
