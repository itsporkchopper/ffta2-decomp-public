#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; u32 e; u32 f; u32 g; u32 h; u16 i; u16 j; u16 k; u16 l; } S;
typedef struct { u32 pad[3]; void (*fn)(int); } O;
extern void Auction_DrawColoredQuad(S *, int);

void Auction_DrawColoredQuadTask(O *o)
{
    S s;
    s.a = 0;
    s.b = 0;
    s.c = 0x100;
    s.d = 0x100;
    s.e = 0;
    s.h = 0;
    s.f = 0xc0;
    s.g = 0xc0;
    s.i = 0x7e10;
    s.j = 0x4000;
    s.k = 0x4000;
    s.l = 0x7e10;
    for (;;) {
        Auction_DrawColoredQuad(&s, 0x12c);
        o->fn(1);
    }
}
