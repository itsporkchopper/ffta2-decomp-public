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

void Graphics_AppendCommandRecord(u32 a, u32 b, u32 c) {
    Ctx *p = gGraphicsCommandContext;
    u32 n = p->na;
    ElemA *e;
#ifdef BUGFIX
    if (n >= p->capA) return;
#else
    //! @bug The queue rejects its final allocated slot.
    if (n + 1 >= p->capA) return;
#endif
    e = p->a + n;
    p->a[n].a = a;
    e->b = b;
    e->c = c;
    gGraphicsCommandContext->na++;
}
