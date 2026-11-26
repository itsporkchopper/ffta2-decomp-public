#include "types.h"

typedef struct {
    u8 pad0[0x58];
    void *animation;
} MenuUnitTintEntryAccess;

typedef struct {
    u8 pad0[0x10];
    void *animationManager;
    u8 pad14[4];
    void *paletteBuffer;
    u8 pad1c[0x148 - 0x1c];
    s8 tintCounter;
} MenuUnitTintContextAccess;

extern MenuUnitTintContextAccess gMenuUnitListRuntimeHeader;
extern void SpriteAnim_SetPaletteOverrideBuffer(void *, void *, void *, s32);
extern void Mem_Free(void *);
extern void SpriteAnim_TintPaletteOverride(void *, void *, s32, s32);

s32 MenuSpritePalette_PollTint(MenuUnitTintEntryAccess *self) {
    MenuUnitTintContextAccess *runtimeAccess = &gMenuUnitListRuntimeHeader;
    if (runtimeAccess->tintCounter < -1) return 0;
    if (self->animation == 0) return 1;
    if (runtimeAccess->tintCounter < 0) {
        if (runtimeAccess->paletteBuffer != 0) {
            SpriteAnim_SetPaletteOverrideBuffer(runtimeAccess->animationManager, self->animation, 0, 0);
            Mem_Free(runtimeAccess->paletteBuffer);
            runtimeAccess->paletteBuffer = 0;
        }
        runtimeAccess->tintCounter = -1;
        return 1;
    }
    SpriteAnim_TintPaletteOverride(runtimeAccess->animationManager, self->animation, 0x7fff, (u8)runtimeAccess->tintCounter);
    runtimeAccess->tintCounter = runtimeAccess->tintCounter - 1;
    return 0;
}
