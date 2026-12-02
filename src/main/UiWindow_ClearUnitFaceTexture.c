#include "types.h"

typedef struct {
    u8 pad[0x9c];
    u32 f9c;
    void *fa0;
} O;

extern void UiWindow_ReleaseUnitFaceTexture(void *faceTextureHandle);

void UiWindow_ClearUnitFaceTexture(O *window)
{
    if (window == 0 || window->fa0 == 0) {
        return;
    }
    UiWindow_ReleaseUnitFaceTexture(window->fa0);
    window->fa0 = 0;
    window->f9c = 0;
}
