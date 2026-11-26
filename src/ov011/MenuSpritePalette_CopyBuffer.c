#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 b4[0x58 - 4];
    void *p58;
    u8 pad5c[0x70 - 0x5c];
} Ent;

typedef struct {
    u8 pad0[8];
    Ent *e8;
    u8 pad0c[4];
    void *p10;
    u8 pad14[4];
    void *p18;
    u8 pad1c[0x145 - 0x1c];
    u8 pad145[3];
    s8 b148;
} G;

extern G gMenuUnitListRuntimeHeader;
extern s32 SpriteAnim_GetPaletteData(void *, void *, void *);
extern void Mem_Free(void *);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void SpriteAnim_SetPaletteOverrideBuffer(void *, void *, void *, s32);

s32 MenuSpritePalette_CopyBuffer(void) {
    G *g = &gMenuUnitListRuntimeHeader;
    Ent *e = &g->e8[((s8 *)g)[0x145] + 1];
    s32 v;
    void *buf;
    s32 sg, m;
    if (e->p58 == 0) return 1;
    v = SpriteAnim_GetPaletteData(g->p10, e->p58, &buf);
    if (v == 0) return 0;
    if (g->p18 != 0) {
        Mem_Free(g->p18);
        g->p18 = 0;
    }
    m = v; sg = v < 0 ? 0 : (m = v, 1);
    g->p18 = Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, sg);
    g->b148 = -2;
    MI_CpuCopy8(buf, g->p18, v);
    SpriteAnim_SetPaletteOverrideBuffer(g->p10, e->p58, g->p18, 0);
    return 1;
}
