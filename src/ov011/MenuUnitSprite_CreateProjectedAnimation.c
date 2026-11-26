#include "types.h"

typedef struct {
    u8 pad0[0x144];
    u32 w144;
} Obj;

typedef struct {
    void *p0;
    u8 pad4[0x58 - 4];
    Obj *p58;
    u8 pad5c[0x6c - 0x5c];
    u16 h6c;
} Self;

typedef struct {
    u8 pad0[0x10];
    void *p10;
    u8 pad14[0x140 - 0x14];
    u32 w140;
} G;

extern G gMenuUnitListRuntimeHeader;
extern s32 func_0208ac10(void);
extern u32 Unit_GetProperty(void *, s32);
extern void SpriteInstance_InitForProjection(void *);
extern u32 Unit_GetDataProperty(void *, s32);
extern Obj *SpriteAnim_Create(void *, u32, u32, s32, s32);
extern void func_0203e0e0(void *, void *);
extern void SpriteAnim_AttachInstance(void *, void *);
extern void SpriteAnim_SetLayerPaletteOffset(void *, s32, u32);
extern void func_ov011_02142af8(void *);
extern void SpriteInstance_SetColor(void *, u32);

static inline BOOL fl(void *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}

void MenuUnitSprite_CreateProjectedAnimation(Self *self) {
    G *g = &gMenuUnitListRuntimeHeader;
    u32 a, b;
    if (self->p58 != 0) return;
    self->h6c = 0;
    if (func_0208ac10() == 0) {
        if (!fl(self->p0, 0x200) && fl(self->p0, 0x2000)) {
            self->h6c = 0x19;
            g->w140 = 1;
        }
    } else if (func_0208ac10() == 4) {
        if (fl(self->p0, 0x8)) self->h6c = 1;
    }
    SpriteInstance_InitForProjection((u8 *)self + 4);
    a = Unit_GetDataProperty(self->p0, 0x53);
    b = Unit_GetDataProperty(self->p0, 0x57);
    self->p58 = SpriteAnim_Create(g->p10, a, self->h6c, 1, 0);
    func_0203e0e0(g->p10, self->p58);
    SpriteAnim_AttachInstance(self->p58, (u8 *)self + 4);
    SpriteAnim_SetLayerPaletteOffset(self->p58, 0, b);
    func_ov011_02142af8(self);
    if (fl(self->p0, 0x200)) {
        SpriteInstance_SetColor((u8 *)self + 4, 0x318c);
    }
    if (self->h6c == 0x19 || self->h6c == 1) {
        self->p58->w144 |= 0x400;
        self->p58->w144 &= ~0x200;
    }
}
