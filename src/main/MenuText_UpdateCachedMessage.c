#include "obj_tile_text.h"
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Obj_DestroyById(s32 *objectIdInOut);
extern void Msg_GetString(u32 messageId, void *textAddressOut, void *out2);
void MenuText_UpdateCachedMessage(s32 *textObjectId, u16 messageId, u16 x, u16 y, u32 bgIndex, u16 *cachedMessageId, u32 fontPaletteEntryIndex)
{
    ObjTileTextCreateInfo textParams;
    if (cachedMessageId != 0) {
        if (*cachedMessageId == messageId) {
            return;
        }
        *cachedMessageId = messageId;
    }
    if (*textObjectId != -1) {
        Obj_DestroyById(textObjectId);
    }
    if (*textObjectId != -1) {
        return;
    }
    MI_CpuFill8(&textParams, 0, sizeof(textParams));
    textParams.bgIndex = 1;
    textParams.fontPaletteEntryIndex = 0;
    Msg_GetString(messageId, &textParams.encodedText, &textParams.textMetadata);
    textParams.positionX = x;
    textParams.positionY = y;
    textParams.fontPaletteEntryIndex = fontPaletteEntryIndex;
    textParams.messageId = messageId;
    textParams.bgIndex = bgIndex;
    *textObjectId = Obj_CreateTileText(&textParams);
}
