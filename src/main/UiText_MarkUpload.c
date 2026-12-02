#include "ui_element.h"

void UiText_MarkUpload(UiTextElement *textElement)
{
    UiElementStorage *storage = textElement->header.storage;
    if (storage->perCellTextBuffers == 0) {
        textElement->uploadMark = 1;
    }
    textElement->uploadMark = textElement->uploadMark | (1 << storage->currentCellIndex);
}
