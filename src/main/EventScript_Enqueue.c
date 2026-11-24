#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *func_020d3a48(void);
void EventScript_Enqueue(s16 v)
{
    Q *q = func_020d3a48();
    s32 n = q->n;
    q->n = n + 1;
    q->q[n] = v;
}
