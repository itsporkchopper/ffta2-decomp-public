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
extern void Graphics_SortCommandLists(void);
extern void DC_FlushRange(u32, u32);
extern void MI_SendGXCommand(s32, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void Graphics_SortAndSubmitCommandLists(void)
{
    u32 i;
    ElemB *e;
    ElemB *e3;
    vu32 *g = (vu32 *)0x4000440;
    u32 z = 0;
    g[0] = z;
    g[5] = z;
    g[0] = 2;
    g[5] = z;
    Graphics_SortCommandLists();
    i = 0;
    goto c1;
b1:
    e = gGraphicsCommandContext->b + i;
    if (e->type == 0x11) goto n1;
    DC_FlushRange(e->a, e->b);
    MI_SendGXCommand(3, e->a, e->b);
n1:
    i++;
c1:
    if (i < gGraphicsCommandContext->nb) goto b1;
    i = 0;
    goto c2;
b2:
    DC_FlushRange(gGraphicsCommandContext->a[i].a, gGraphicsCommandContext->a[i].b);
    MI_SendGXCommand(3, gGraphicsCommandContext->a[i].a, gGraphicsCommandContext->a[i].b);
    i++;
c2:
    if (i < (*(Ctx *volatile *)&gGraphicsCommandContext)->na) goto b2;
    i = 0;
    goto c3;
b3:
    e3 = gGraphicsCommandContext->b + i;
    if (e3->type == 0x12) goto n3;
    DC_FlushRange(e3->a, e3->b);
    MI_SendGXCommand(3, e3->a, e3->b);
n3:
    i++;
c3:
    if (i < gGraphicsCommandContext->nb) goto b3;
}
