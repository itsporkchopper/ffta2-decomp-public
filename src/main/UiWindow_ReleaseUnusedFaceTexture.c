#include "types.h"

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    s32 flag : 1;
    s32 rest : 31;
} E;

extern void UiTexture_ReleaseIfPresent(u32 h);

void UiWindow_ReleaseUnusedFaceTexture(E *e)
{
    if (e == 0) {
        return;
    }
    if (e->b4 != 0) {
        return;
    }
    if (e->flag != 0) {
        return;
    }
    if (e->f0 == 0) {
        return;
    }
    UiTexture_ReleaseIfPresent(e->f0);
    e->f0 = 0;
}
