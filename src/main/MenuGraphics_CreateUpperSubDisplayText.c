#include "menu_graphics_sub_display_text.h"
#include "obj_tile_text.h"
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Msg_GetString(u16 messageId, u8 **encodedTextOut, u32 *out2);
void MenuGraphics_CreateUpperSubDisplayText(u32 bgIndex, u16 messageId)
{
    ObjTileTextCreateInfo textParameters;
    MI_CpuFill8(&textParameters, 0, sizeof(textParameters));
    textParameters.bgIndex = 1;
    textParameters.fontPaletteEntryIndex = 0;
    textParameters.positionX = 0x28;
    textParameters.positionY = 0x18;
    textParameters.width = 0;
    textParameters.height = 0;
    Msg_GetString(messageId, &textParameters.encodedText, &textParameters.textMetadata);
    textParameters.glyphAdvanceReduction = 0;
    textParameters.unused_0d = 0;
    textParameters.fontPaletteEntryIndex = 2;
    textParameters.bgIndex = bgIndex;
    textParameters.messageId = messageId;
    gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId = Obj_CreateTileText(&textParameters);
}
