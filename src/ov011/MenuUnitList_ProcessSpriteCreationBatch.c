#include "types.h"

typedef struct {
    u8 pad0[0x70];
} Ent;

typedef struct {
    u8 pad0[8];
    Ent *e8;
    u8 pad0c[0x145 - 0xc];
    s8 b145;
    s8 b146;
    s8 b147;
} G;

extern G gMenuUnitListRuntimeHeader;
extern void MenuUnitSprite_CreateProjectedAnimation(Ent *);

#pragma opt_strength_reduction off
s32 MenuUnitList_ProcessSpriteCreationBatch(void) {
    G *g = &gMenuUnitListRuntimeHeader;
    s32 ret = 0;
    s32 i;
    if (g->b146 >= g->b145) return 0;
    i = g->b146;
    goto cond;
body:
    if (i >= g->b145) goto done;
    MenuUnitSprite_CreateProjectedAnimation(&g->e8[i]);
    ret = 1;
    i++;
cond:
    if (i < g->b146 + g->b147) goto body;
done:
    g->b146 += g->b147;
    return ret;
}
