#include "types.h"
typedef struct { u32 f0, f4, p8, pc, f10, f14, f18; } S;
typedef struct { u32 f0, f4; u32 p8; u32 fc; S *f10; u32 f14, f18; float f1c; u8 p20[8]; u8 f28; u8 p29[7]; s32 f2c; } E;
typedef struct { u8 p[0x38]; struct { u8 p[0x28]; s16 h28; } *f38; } T;
extern E *BattleVisual_CreateDisplayInstance(void *, u8, u32, u32, u32);
extern T *Graphics_FindDisplayInstanceNode(S *, u32);
extern s32 Graphics_SetDisplayInstanceNumber(S *, u32, u32, u32);
extern s32 Graphics_CountDisplayNodeSiblings(T *);
#pragma opt_propagation off
E *BattleVisual_CreateNumericDisplayInstance(u8 *g, u32 b, u32 c, u8 d)
{
    E *e;
    T *t;
    s32 r;
    u32 k = 4; u32 z, o;
    o = c;
    if (o) o = c;
    switch (o) { default: z = 0; break; case 0: z = 1; }
    e = BattleVisual_CreateDisplayInstance(g, c != 0, d, z, 5);
    if (e == 0) return 0;
    e->f10->f10 = *(u32 *)(g + 0x6e0);
    e->f10->f14 = *(u32 *)(g + 0x6e4);
    t = Graphics_FindDisplayInstanceNode(e->f10, k);
    r = Graphics_SetDisplayInstanceNumber(e->f10, k, b, 0);
    e->f10->f18 = 0x1b;
    r = Graphics_CountDisplayNodeSiblings(t) - r;
    e->f28 = d;
    t->f38->h28 = (-(r << 3)) >> 1;
    return e;
}
