#include "types.h"

typedef struct {
    u8 pad0[0xa];
    u16 ha;
} Inner;

typedef struct {
    Inner *p0;
    u8 pad4[0x58 - 4];
    void *p58;
} Self;

typedef struct {
    u8 pad0[0x10];
    void *p10;
} G;

extern G gMenuUnitListRuntimeHeader;
extern s32 PartyMenu_GetEntryMode(void);
extern u32 Unit_GetProperty(void *, s32);
extern void SpriteAnim_DetachInstance(void *, void *);
extern void SpriteAnim_Release(void *, void *);

static inline BOOL fl(void *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}

void MenuUnitSprite_ReleaseEntryAnimation(Self *self) {
    G *g = &gMenuUnitListRuntimeHeader;
    s32 r;
    if (self->p58 != 0) {
        SpriteAnim_DetachInstance(self->p58, (u8 *)self + 4);
        SpriteAnim_Release(g->p10, self->p58);
        self->p58 = 0;
    }
    r = PartyMenu_GetEntryMode();
    if (r != 0 && (u8)(r + 0xfc) > 1) return;
    if (fl(self->p0, 0x200)) return;
    if (!fl(self->p0, 0x2000)) return;
    self->p0->ha &= ~0x2000;
}
