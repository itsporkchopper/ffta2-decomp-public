#include "obj_tile_text.h"
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Text_ResolveSubstitution(u32 substitutionId, u32 *arg);
extern void Msg_GetString(u16 messageId, u8 **encodedTextOut, u32 *out2);
u32 Auction_CreateTextObject(u32 messageSelector, u32 gridX, u32 gridY) {
    ObjTileTextCreateInfo descriptor;
    MI_CpuFill8(&descriptor, 0, sizeof(descriptor));
    descriptor.bgIndex = 1;
    descriptor.fontPaletteEntryIndex = 0;
    descriptor.positionX = gridX * 8;
    descriptor.positionY = gridY * 8;
    descriptor.width = 0;
    descriptor.height = 0;
    if (messageSelector == 1) {
        descriptor.encodedText = (u8 *)Text_ResolveSubstitution(messageSelector, 0);
    } else {
        Msg_GetString(messageSelector, &descriptor.encodedText, &descriptor.textMetadata);
        descriptor.messageId = messageSelector;
    }
    descriptor.glyphAdvanceReduction = 0;
    descriptor.unused_0d = 0;
    descriptor.fontPaletteEntryIndex = 0;
    descriptor.bgIndex = 1;
    return Obj_CreateTileText(&descriptor);
}
