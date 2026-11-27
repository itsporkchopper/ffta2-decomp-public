#include "types.h"

typedef struct { u8 b[0x18]; } T;
typedef struct { s16 a; s16 n; u8 pad[0x194]; T e[1]; } A;

void *Battle_ReserveStateChangeOrTileInteractionRecord(A *p)
{
    s16 i = p->n;
    p->n = i + 1;
    return &p->e[i];
}
