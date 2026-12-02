#include "ui_element.h"

extern void UiText_RebuildBuffer(UiTextElement *textElement);

void UiElements_RebuildTextBuffers(UiElementStorage *storage)
{
    UiTextElement *textElement;
    s32 i;

    if (storage == 0 || storage->resource == 0 || storage->elements == 0) {
        return;
    }
    i = storage->elementCount - 1;
    goto cond;
body:
    textElement = (UiTextElement *)storage->elements[i];
    if (textElement->header.kind == UI_ELEMENT_KIND_TEXT) {
        UiText_RebuildBuffer(textElement);
        textElement->uploadMark = 0;
    }
    i--;
cond:
    if (i >= 0) goto body;
}
