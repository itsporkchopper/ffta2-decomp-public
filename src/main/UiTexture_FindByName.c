#include "types.h"
typedef struct { u8 pad[0x1c]; u8 name[0x68]; } T;
extern T gUiTextureCache[];
extern s32 strcmp(void *, s32);
T *UiTexture_FindByName(s32 k) {
    T *p;
    s32 i;
    p = gUiTextureCache;
    i = 0;
    goto cond;
body:
    if (strcmp(p->name, k) == 0) {
        return p;
    }
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
