#include "types.h"

typedef struct { u8 pad[0xc]; u8 fc; } CB;
typedef struct { CB *f0; } P;
typedef struct { u32 f0; u32 f4; P *f8; } S;

extern void Mem_Free(P *);

void EventScript_FinalizeTaskContext(S *s)
{
    P *p = s->f8;
    CB *cb = p->f0;
    if (cb != 0) cb->fc = 1;
    Mem_Free(p);
    s->f8 = 0;
}
