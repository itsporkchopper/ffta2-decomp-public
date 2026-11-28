#include "types.h"

typedef struct {
    void *p0;
    void *p4;
    u32 f8_0 : 8;
    u32 intensityWeight : 8;
    u32 f8_2 : 16;
    u8 padc[8];
    s32 f14;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 b1c;
    u8 b1d;
    u16 h1e;
} UiElementIntensityPrefixView;

void UiElement_SetIntensityWeight(UiElementIntensityPrefixView *element, u32 intensityWeight)
{
    element->intensityWeight = (u8)(intensityWeight & 0x1f);
}
