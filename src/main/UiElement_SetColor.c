#include "types.h"

typedef struct {
    void *p0;
    void *p4;
    u32 f8_0 : 8;
    u32 f8_1 : 8;
    u32 f8_2 : 16;
    u8 padc[8];
    s32 f14;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 b1c;
    u8 b1d;
    u16 color;
} UiElementColorPrefixView;

extern u32 UiColor_Get(u32 colorIndex);

void UiElement_SetColor(UiElementColorPrefixView *element, u32 colorIndex)
{
    element->color = UiColor_Get(colorIndex);
}
