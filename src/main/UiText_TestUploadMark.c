#include "ui_element.h"

s32 UiText_TestUploadMark(UiTextElement *textElement)
{
    UiElementStorage *storage = textElement->header.storage;
    if (!storage->perCellTextBuffers) {
        return textElement->uploadMark;
    }
    return (textElement->uploadMark >> storage->currentCellIndex) & 1;
}
