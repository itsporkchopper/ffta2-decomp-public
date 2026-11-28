#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 projectionInstance[0x58 - 4];
    void *animation;
    u8 pad5c[0x70 - 0x5c];
} MenuSpritePaletteCopyEntryView;

typedef struct {
    u8 pad0[8];
    MenuSpritePaletteCopyEntryView *entries;
    u8 pad0c[4];
    void *animationManager;
    u8 pad14[4];
    void *paletteOverrideBuffer;
    u8 pad1c[0x145 - 0x1c];
    u8 pad145[3];
    s8 tintCounter;
} MenuSpritePaletteCopyRuntimePrefixView;

extern MenuSpritePaletteCopyRuntimePrefixView gMenuUnitListRuntimeHeader;
extern s32 SpriteAnim_GetPaletteData(void *, void *, void *);
extern void Mem_Free(void *);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void SpriteAnim_SetPaletteOverrideBuffer(void *, void *, void *, s32);

s32 MenuSpritePalette_CopyBuffer(void) {
    MenuSpritePaletteCopyRuntimePrefixView *runtime = &gMenuUnitListRuntimeHeader;
    MenuSpritePaletteCopyEntryView *stagingEntry = &runtime->entries[((s8 *)runtime)[0x145] + 1];
    s32 paletteByteCount;
    void *sourcePaletteData;
    s32 allocateFromFront, signedAllocationByteCount;
    if (stagingEntry->animation == 0) return 1;
    paletteByteCount = SpriteAnim_GetPaletteData(runtime->animationManager, stagingEntry->animation, &sourcePaletteData);
    if (paletteByteCount == 0) return 0;
    if (runtime->paletteOverrideBuffer != 0) {
        Mem_Free(runtime->paletteOverrideBuffer);
        runtime->paletteOverrideBuffer = 0;
    }
    signedAllocationByteCount = paletteByteCount; allocateFromFront = paletteByteCount < 0 ? 0 : (signedAllocationByteCount = paletteByteCount, 1);
    runtime->paletteOverrideBuffer = Mem_AllocFromHeap(3, signedAllocationByteCount >= 0 ? signedAllocationByteCount : -signedAllocationByteCount, 2, allocateFromFront);
    runtime->tintCounter = -2;
    MI_CpuCopy8(sourcePaletteData, runtime->paletteOverrideBuffer, paletteByteCount);
    SpriteAnim_SetPaletteOverrideBuffer(runtime->animationManager, stagingEntry->animation, runtime->paletteOverrideBuffer, 0);
    return 1;
}
