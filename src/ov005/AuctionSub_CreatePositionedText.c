#include "obj_tile_text.h"

extern void MI_CpuFill8(void *, u32, u32);
extern u32 Text_ResolveSubstitution(u32, u32 *);
extern void Msg_GetString(u16, void *, void *);

u32 AuctionSub_CreatePositionedText(int messageSelector, u32 gridX, int gridY)
{
    ObjTileTextCreateInfo parameters;

    MI_CpuFill8(&parameters, 0, sizeof(parameters));
    parameters.bgIndex = 1;
    parameters.fontPaletteEntryIndex = 0;
    parameters.positionX = gridX << 3;
    parameters.positionY = gridY << 3;
    parameters.width = 0;
    parameters.height = 0;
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
