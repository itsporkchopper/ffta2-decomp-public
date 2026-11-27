#include "types.h"

typedef struct {
    u8 pad[0x9c];
    u32 f9c;
    void *fa0;
} O;

extern void UiWindow_ReleaseUnitFaceTexture(void *h);

void UiWindow_ClearUnitFaceTexture(O *o)
{
    if (o == 0 || o->fa0 == 0) {
        return;
    }
    UiWindow_ReleaseUnitFaceTexture(o->fa0);
    o->fa0 = 0;
    o->f9c = 0;
}
