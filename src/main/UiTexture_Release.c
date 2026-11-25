#include "types.h"
typedef struct { u8 pad[0x84]; } T;
extern struct { T e[0x18]; s32 n; } gUiTextureCache;
extern void UiTexture_ReleaseStorage(T *);
void UiTexture_Release(T *t) {
    s32 i;
    T *p = gUiTextureCache.e;
    if (t == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (p == t) goto done;
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
done:
    UiTexture_ReleaseStorage(t);
    gUiTextureCache.n--;
}
