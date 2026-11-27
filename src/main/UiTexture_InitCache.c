#include "types.h"
typedef struct { s32 f0; s32 f4; } P;
typedef struct { u8 pad[0x38]; s32 f38; P f3c[8]; u8 pad2[8]; } T;
extern T gUiTextureCache[];
extern s32 gUiTextureSharedPixelPoolOffset[];
extern void MI_CpuFill8(void *, u32, u32);
void UiTexture_InitCache(void) {
    T *p = gUiTextureCache;
    s32 i;
    s32 j;
    MI_CpuFill8(p, 0, 0xc64);
    i = 0;
    goto cond;
body:
    p->f38 = -1;
    j = 0;
    goto jcond;
jbody:
    p->f3c[j].f0 = -1;
    j++;
jcond:
    if (j < 8) goto jbody;
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
    MI_CpuFill8(gUiTextureSharedPixelPoolOffset, 0, 0x10);
    gUiTextureSharedPixelPoolOffset[0] = -1;
}
