#include "types.h"

typedef struct { u8 pad[8]; u32 lo : 8; u32 mid : 14; u32 visible : 1; } ChoiceRowImageAccess;
typedef struct { u8 pad[0x28]; s8 f28; u8 pad2[7]; s32 choicePending; s32 choiceSelected; } CharaMakeChoiceStateAccess;

extern ChoiceRowImageAccess *UiElement_FindById(u8 *, s32);
extern void UiImage_UpdatePolygonId(ChoiceRowImageAccess *);
extern void UiImage_ClearPolygonId(ChoiceRowImageAccess *);

s32 CharaMake_UpdateChoiceRowImages(u8 *self, u8 *elements, s32 unused, s32 itemIndex) {
    u8 *list = *(u8 **)(self + 0x7c);
    s32 isCurrentItem = 0;
    s32 currentItemIndex;
    ChoiceRowImageAccess *image;
    if (list == 0) {
        currentItemIndex = 0;
    } else {
        currentItemIndex = *(s16 *)(list + 0x9e) * (*(s16 *)(list + 0xa6) + *(s16 *)(list + 0xa4))
            + (*(s16 *)(list + 0xa8) + *(s16 *)(list + 0xa2));
    }
    if (itemIndex == currentItemIndex) isCurrentItem = 1;
    image = UiElement_FindById(elements, 0);
    image->visible = isCurrentItem && ((CharaMakeChoiceStateAccess *)*(u8 **)(self + 0x80))->choicePending != 0;
    image = UiElement_FindById(elements, 1);
    image->visible = isCurrentItem && ((CharaMakeChoiceStateAccess *)*(u8 **)(self + 0x80))->choiceSelected != 0;
    if (isCurrentItem && ((CharaMakeChoiceStateAccess *)*(u8 **)(self + 0x80))->choiceSelected != 0) {
        image->lo = ((CharaMakeChoiceStateAccess *)*(u8 **)(self + 0x80))->f28 & 0x1f;
        UiImage_UpdatePolygonId(image);
    } else {
        UiImage_ClearPolygonId(image);
    }
    return 1;
}
