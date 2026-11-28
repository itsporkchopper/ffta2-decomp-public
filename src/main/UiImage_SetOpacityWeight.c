#include "types.h"

typedef struct {
    void *p0;
    void *p4;
    u32 opacityWeight : 8;
    u32 f8_1 : 8;
    u32 f8_2 : 16;
    u8 padc[8];
    s32 f14;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 b1c;
    u8 b1d;
    u16 h1e;
} UiImageOpacityPrefixView;

void UiImage_SetOpacityWeight(UiImageOpacityPrefixView *image, u32 opacityWeight)
{
    image->opacityWeight = opacityWeight & 0x1f;
}
