#include "types.h"

typedef struct { u32 a, b, c, type; } ElemB;
typedef struct { u32 a, b, c; } ElemA;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    ElemA *a;
    u32 capA;
    u32 na;
    ElemB *b;
    u32 capB;
    u32 nb;
} Ctx;
extern Ctx *gGraphicsCommandContext;

void Graphics_AppendTypedCommandRecord(u32 a, u32 b, u32 c, s32 d) {
    Ctx *p = gGraphicsCommandContext;
    u32 n = p->nb;
    ElemB *e;
    ElemB *base;
#ifdef BUGFIX
    if (n >= p->capB) return;
#else
    //! @bug The queue rejects its final allocated slot.
    if (n + 1 >= p->capB) return;
#endif
    base = p->b;
    base[n].a = a;
    e = base + n;
    e->b = b;
    e->c = c;
    if (d < 2) e->type = 0x11;
    else e->type = 0x12;
    gGraphicsCommandContext->nb++;
}
