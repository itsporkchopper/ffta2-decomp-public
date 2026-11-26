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
    u8 pad0c[0x145 - 0xc];
    u8 pad145[3];
    s8 b148;
} G;

extern G gMenuUnitListRuntimeHeader;
extern void SpriteInstance_InitForProjection(void *);
extern void SpriteAnim_AttachInstance(void *, void *);
extern void func_ov011_02142af8(void *);

void MenuUnitSprite_TransferStagedAnimation(Ent *self) {
    G *g = &gMenuUnitListRuntimeHeader;
    Ent *e = &g->e8[((s8 *)g)[0x145] + 1];
    void *p = e->p58;
    if (p == 0) return;
    if (self->p58 != 0) return;
    self->p58 = p;
    SpriteInstance_InitForProjection(self->b4);
    SpriteAnim_AttachInstance(self->p58, self->b4);
    func_ov011_02142af8(self);
    g->b148 = 0x1f;
    e->p58 = 0;
}
