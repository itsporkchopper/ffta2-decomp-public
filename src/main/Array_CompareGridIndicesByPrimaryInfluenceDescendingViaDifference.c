#include "types.h"
typedef struct { u8 a, b, c, d; } E;
typedef struct { u8 pad[0x1100c]; E e[1]; } G;
extern G *gBattleCurrentUnitAiRuntime;
extern s32 Array_CompareGridIndicesByRandomKey(u16 *a, u16 *b);
s32 Array_CompareGridIndicesByPrimaryInfluenceDescendingViaDifference(u16 *a, u16 *b)
{
    G *g = gBattleCurrentUnitAiRuntime;
    E *x = &g->e[*a];
    E *y = &g->e[*b];
    s32 p = x->b - x->a;
    s32 q = x->b - y->a;
    if (p < q) return -1;
    if (p > q) return 1;
    return Array_CompareGridIndicesByRandomKey(a, b);
}
