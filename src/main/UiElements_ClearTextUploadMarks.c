#include "ui_element.h"

void UiElements_ClearTextUploadMarks(UiElementStorage *storage)
{
    s32 i;
    UiTextElement *textElement;

    if (storage == 0 || storage->resource == 0 || storage->elements == 0) {
        return;
    }
    i = storage->elementCount - 1;
    goto cond;
body:
    textElement = (UiTextElement *)storage->elements[i];
    i--;
    if (textElement->header.kind == UI_ELEMENT_KIND_TEXT) {
        textElement->uploadMark = 0;
    }
cond:
    if (i >= 0) goto body;
}
