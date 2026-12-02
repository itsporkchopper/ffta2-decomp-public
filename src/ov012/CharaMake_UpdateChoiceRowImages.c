#include "chara_make.h"

extern UiElement *UiElement_FindById(void *, s32);
extern void UiImage_UpdatePolygonId(UiElement *);
extern void UiImage_ClearPolygonId(UiElement *);

s32 CharaMake_UpdateChoiceRowImages(CharaMakeChoiceListWindow *self, void *elements, s32 unused, s32 itemIndex) {
    UiList *list = self->list;
    s32 isCurrentItem = 0;
    s32 currentItemIndex;
    UiElement *image;
    if (list == 0) {
        currentItemIndex = 0;
    } else {
        currentItemIndex = list->columnCount * (list->scrollRow + list->cursorRow)
            + (list->scrollColumn + list->cursorColumn);
    }
    if (itemIndex == currentItemIndex) isCurrentItem = 1;
    image = UiElement_FindById(elements, 0);
    image->visible = isCurrentItem && self->state->choiceInputEnabled != 0;
    image = UiElement_FindById(elements, 1);
    image->visible = isCurrentItem && self->state->choiceConfirmed != 0;
    if (isCurrentItem && self->state->choiceConfirmed != 0) {
        image->opacityWeight = self->state->choiceOpacity & 0x1f;
        UiImage_UpdatePolygonId(image);
    } else {
        UiImage_ClearPolygonId(image);
    }
    return 1;
}
