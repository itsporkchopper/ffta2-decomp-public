#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { u32 f0; u16 h4, h6; u8 b8, b9, b10, b11; } R;
typedef struct { u8 p[0x44]; u16 h44[5]; } G;
extern u32 Unit_GetProperty(G *, u32);
extern s32 ItemAbility_BuildLearningRows(G *, u32, u32, R *);
u32 Unit_GetEquipmentSlotAbilityLossMask(G *g, u8 idx0)
{
    s32 k;
    u32 idx;
    R buf[3];
    u32 f = 0;
    u32 h;
    s32 n;
    s32 j;
    u32 v;
    if (g == 0) return f;
    if (idx0 >= 5) return f;
    v = g->h44[idx0];
    if (v < 1 || v > 0x19b) return 0;
    n = ItemAbility_BuildLearningRows(g, v, 3, buf);
    j = f;
    goto c1;
b1:
    if (buf[j].b8 == 0) goto n1;
    h = buf[j].h4;
    if (h >= 1 && h <= 0x335) goto n1;
    if (buf[j].b11 & 0x80) goto n1;
    if (h >= 0x336 && h <= 0x352) {
        if (h == (u16)Unit_GetProperty(g, 0x28)) f |= 1;
    } else if (h >= 0x353 && h <= 0x37a) {
        if (h == (u16)Unit_GetProperty(g, 0x29)) f |= 2;
    }
n1:
    j++;
c1:
    if (j < n) goto b1;
    j = 0;
    goto c2;
b2:
    if (j == idx0) goto n2;
    v = g->h44[j];
    if (v < 1 || v > 0x19b) goto n2;
    n = ItemAbility_BuildLearningRows(g, v, 3, buf);
    k = 0;
    goto c3;
b3:
    if (buf[k].b8 == 0) goto n3;
    h = buf[k].h4;
    if (h >= 1 && h <= 0x335) goto n3;
    if (h >= 0x336 && h <= 0x352) {
        if (h == (u16)Unit_GetProperty(g, 0x28)) f &= ~1;
    } else if (h >= 0x353 && h <= 0x37a) {
        if (h == (u16)Unit_GetProperty(g, 0x29)) f &= ~2;
    }
n3:
    k++;
c3:
    if (k < n) goto b3;
n2:
    j++;
c2:
    if (j < 5) goto b2;
    return f;
}
