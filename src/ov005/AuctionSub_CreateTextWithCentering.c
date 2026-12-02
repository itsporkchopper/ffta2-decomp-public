#include "obj_tile_text.h"

extern void MI_CpuFill8(void *, u32, u32);
extern u32 Text_ResolveSubstitution(u32, u32 *);
extern void Msg_GetString(u16, void *, void *);

u32 AuctionSub_CreateTextWithCentering(u32 messageSelector, s32 gridX, s32 gridY, u32 centerHorizontally)
{
    ObjTileTextCreateInfo parameters;

    MI_CpuFill8(&parameters, 0, sizeof(parameters));
    parameters.bgIndex = 1;
    parameters.fontPaletteEntryIndex = 0;
    parameters.positionX = gridX << 3;
    parameters.positionY = gridY << 3;
    parameters.width = 0;
    parameters.height = 0;
    parameters.centerHorizontally = centerHorizontally;
    if (messageSelector == 1) {
        parameters.encodedText = (u8 *)Text_ResolveSubstitution(messageSelector, 0);
    } else {
        Msg_GetString(messageSelector, &parameters.encodedText, &parameters.textMetadata);
        parameters.messageId = messageSelector;
    }
    parameters.glyphAdvanceReduction = 0;
    parameters.unused_0d = 0;
    parameters.fontPaletteEntryIndex = 0;
    parameters.bgIndex = 1;
    return Obj_CreateTileText(&parameters);
}
