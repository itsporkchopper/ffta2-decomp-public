#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 unitAddress;
    u8 pad84[0x98 - 0x84];
    u32 f98_0 : 6;
    u32 f98_6 : 1;
    u32 f98_r : 25;
    u32 f9c;
    void *faceTextureHandle;
} O;

extern void UiWindow_ReleaseUnitFaceTexture(void *faceTextureHandle);
extern void *UiWindow_AcquireUnitFaceTexture(u32 unitAddress, u32 *out);

s32 UiWindow_RefreshUnitFaceTexture(O *window)
{
    u32 requestSucceeded;
    u32 unitAddress;
    void *previousFaceTextureHandle;

    if (window == 0) {
        return 0;
    }
    previousFaceTextureHandle = window->faceTextureHandle;
    unitAddress = window->unitAddress;
    if (previousFaceTextureHandle != 0) {
        UiWindow_ReleaseUnitFaceTexture(previousFaceTextureHandle);
    }
    window->faceTextureHandle = UiWindow_AcquireUnitFaceTexture(unitAddress, &requestSucceeded);
    window->f9c = 0;
    if (window->faceTextureHandle == 0) {
        if (requestSucceeded != 0) {
            window->f9c = unitAddress;
            return 0;
        }
    }
    window->f98_6 = 1;
    return 1;
}
