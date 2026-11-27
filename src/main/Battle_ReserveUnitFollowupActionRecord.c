#include "types.h"

typedef struct { s16 n; u8 pad[0x16]; u8 e[1][0x20]; } A;

void *Battle_ReserveUnitFollowupActionRecord(A *p)
{
    s16 i = p->n;
    p->n = i + 1;
    return p->e[i];
}
