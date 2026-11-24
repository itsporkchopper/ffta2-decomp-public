#include "types.h"
typedef struct { u8 pad[0x84]; } T;
extern T gUiTextureCache[];
extern void UiTexture_Release(T *);
void func_020a2c4c(void) {
    T *p = gUiTextureCache;
    s32 i = 0;
    goto cond;
body:
    UiTexture_Release(p);
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
}
