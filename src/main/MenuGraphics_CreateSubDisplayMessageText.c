#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_sub_display_text.h"
#include "obj_tile_text.h"
extern s32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Msg_GetString(u32 messageId, u8 **encodedTextOut, u32 *out2);
extern void EventScript_ReadSelectedMessageRecord(u32 *messageRecord);
void MenuGraphics_CreateSubDisplayMessageText(u32 bgIndex, u32 messageId)
{
    ObjTileTextCreateInfo textParameters;
    u32 selectedMessageRecord[4];
    s32 sharedSubDisplaySetupRequested;
    MI_CpuFill8(&textParameters, 0, sizeof(textParameters));
    textParameters.bgIndex = 1;
    textParameters.fontPaletteEntryIndex = 0;
    MI_CpuFill8(selectedMessageRecord, 0, 0x10);
    sharedSubDisplaySetupRequested = gMenuGraphicsSubDisplayTransitionOffsetX[10];
    textParameters.positionX = 0x20;
    textParameters.positionY = 0;
    textParameters.width = 0;
    textParameters.height = 0;
    if (sharedSubDisplaySetupRequested != 0) {
        Msg_GetString(messageId, &textParameters.encodedText, &textParameters.textMetadata);
    } else {
        selectedMessageRecord[1] = 0;
        EventScript_ReadSelectedMessageRecord(selectedMessageRecord);
        if (selectedMessageRecord[1] == 0) {
            Msg_GetString(0xbb8, &textParameters.encodedText, &textParameters.textMetadata);
        } else {
            textParameters.encodedText = (u8 *)selectedMessageRecord[1];
            textParameters.textMetadata = selectedMessageRecord[2];
        }
    }
    textParameters.glyphAdvanceReduction = 0;
    textParameters.unused_0d = 0;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant == 1) {
        textParameters.fontPaletteEntryIndex = 5;
    } else {
        textParameters.fontPaletteEntryIndex = 1;
    }
    textParameters.bgIndex = bgIndex;
    gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId = Obj_CreateTileText(&textParameters);
}
