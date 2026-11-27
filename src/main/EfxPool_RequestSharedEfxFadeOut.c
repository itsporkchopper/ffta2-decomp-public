#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} gEfxPoolSharedMagicResourceHandle;
extern void EfxElement_SetSceneActorCaptureEnabled(u32);

void EfxPool_RequestSharedEfxFadeOut(void)
{
    if (gEfxPoolSharedMagicResourceHandle.w8 == 0) {
        return;
    }
    gEfxPoolSharedMagicResourceHandle.wc = 1;
    EfxElement_SetSceneActorCaptureEnabled(1);
}
