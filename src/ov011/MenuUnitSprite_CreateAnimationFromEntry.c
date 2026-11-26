#include "types.h"

typedef struct {
    u8 pad0[0x144];
    u32 w144;
} Prim;

typedef struct {
    void *p0;
    u8 pad4[0x58 - 4];
    Prim *p58;
    u8 pad5c[0x6c - 0x5c];
    u16 h6c;
    u8 pad6e[0x70 - 0x6e];
} Ent;

typedef struct {
    u8 pad0[8];
    Ent *e8;
    u8 pad0c[4];
    void *p10;
    u8 pad14[0x145 - 0x14];
} G;

extern G data_ov011_02143ca8;
extern u32 Unit_GetProperty(void *, s32);
extern u32 UnitData_GetProperty(u32, u32, u32);
extern Prim *SpriteAnim_Create(void *, u32, u32, s32, s32);
extern void func_0203e0e0(void *, void *);

void MenuUnitSprite_CreateAnimationFromEntry(Ent *self, u32 a) {
    G *g = &data_ov011_02143ca8;
    Ent *e = &g->e8[((s8 *)g)[0x145] + 1];
    u32 r;
    if (e->p58 != 0) return;
    r = Unit_GetProperty(self->p0, 4);
    r = UnitData_GetProperty(r & 0xff, a, 0x53);
    e->p58 = SpriteAnim_Create(g->p10, r, self->h6c, 1, 0);
    func_0203e0e0(g->p10, e->p58);
    if ((e->h6c = self->h6c) == 0x19 || e->h6c == 1) {
        e->p58->w144 |= 0x400;
        e->p58->w144 &= ~0x200;
    }
}
