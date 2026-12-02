#include "types.h"

typedef struct EfxBg3ResourceView { u8 pad[0x1c]; u32 screenDataByteCount; } EfxBg3ResourceView;
extern s32 MenuGraphics_GetSceneTaskIndex(void);
extern void TransferQueue_Push(s32 transferKind, s32 destination, s32 sourceBuffer, u32 byteCount);
extern void *Mem_AllocByCategory(u32 signedSize, s32 category);
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern void DC_FlushRange(void *p, u32 a);
extern void GX_LoadBG3Scr(void *source, s32 offset, u32 byteCount);
extern void Mem_FreeAny(void *ptr);
extern void Efx_ReleaseBg3PayloadBuffers(void *bg3Resource);

void Efx_ClearBg3Resource(EfxBg3ResourceView *bg3Resource)
{
    void *zeroedScreenBuffer;
    if (bg3Resource->screenDataByteCount != 0) {
        if (MenuGraphics_GetSceneTaskIndex() != 0x13) {
            TransferQueue_Push(0xd, 0, 0, bg3Resource->screenDataByteCount);
        } else {
            zeroedScreenBuffer = Mem_AllocByCategory(bg3Resource->screenDataByteCount, 2);
            MI_CpuFill8(zeroedScreenBuffer, 0, bg3Resource->screenDataByteCount);
            DC_FlushRange(zeroedScreenBuffer, bg3Resource->screenDataByteCount);
            GX_LoadBG3Scr(zeroedScreenBuffer, 0, bg3Resource->screenDataByteCount);
            Mem_FreeAny(zeroedScreenBuffer);
        }
    }
    Efx_ReleaseBg3PayloadBuffers(bg3Resource);
}
