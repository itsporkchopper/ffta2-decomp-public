#include "types.h"

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    s32 flag : 1;
    s32 rest : 31;
} E;

extern void UiTexture_ReleaseIfPresent(u32 h);

void UiWindow_ReleaseUnusedFaceTexture(E *faceTextureSlot)
{
    if (faceTextureSlot == 0) {
        return;
    }
    if (faceTextureSlot->b4 != 0) {
        return;
    }
    if (faceTextureSlot->flag != 0) {
        return;
    }
    if (faceTextureSlot->f0 == 0) {
        return;
    }
    UiTexture_ReleaseIfPresent(faceTextureSlot->f0);
    faceTextureSlot->f0 = 0;
}
