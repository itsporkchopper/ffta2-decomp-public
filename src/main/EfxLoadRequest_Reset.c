#include "types.h"
extern void Mem_FreeThunk(u32 p);
typedef struct { u32 a, b, c, d; } S;
void EfxLoadRequest_Reset(S *s)
{
    if (s == 0) return;
    s->a = 0;
    s->d = 0;
    if (s->c != 0) Mem_FreeThunk(s->c);
    s->c = 0;
    s->b = 0;
}
