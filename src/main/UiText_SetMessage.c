#include "ui_element.h"

extern void Msg_GetString(u32 messageId, s32 *textAddressOut, s32 *out2);
extern void Heap_FreeById(s32 heapIndex, s32 *address);
extern u32 Text_CountExpandedUnits(s32 text);
extern s32 Heap_AllocById(s32 heapIndex, u32 sizeBytes);
extern s32 UiText_TestUploadMark(UiTextElement *textElement);
extern void *UiText_GetBufferAddress(UiTextElement *textElement);
extern void Text_BuildGlyphUpload(void *destination, s32 text, s32 unused, s32 immediateUpload);
extern void UiText_MarkUpload(UiTextElement *textElement);

void UiText_SetMessage(UiTextElement *textElement, u32 messageId)
{
    if (messageId == 0xffff) {
        textElement->text = 0;
        textElement->unk_1c = 0;
        return;
    }
    Msg_GetString(messageId, &textElement->text, &textElement->unk_1c);
    if (textElement->header.storage->perCellTextBuffers == 0) {
        if ((textElement->textFlags & UI_TEXT_FLAG_BUFFER_NOT_OWNED) == 0) {
            if (textElement->bufferAddress != -1) {
                Heap_FreeById(1, &textElement->bufferAddress);
                textElement->bufferAddress = -1;
            }
            textElement->bufferAddress = Heap_AllocById(1, Text_CountExpandedUnits(textElement->text) << 6);
        }
        textElement->uploadMark = 0;
    }
    if (UiText_TestUploadMark(textElement) != 0) {
        return;
    }
    Text_BuildGlyphUpload(UiText_GetBufferAddress(textElement), textElement->text, textElement->unk_1c, 0);
    UiText_MarkUpload(textElement);
}
