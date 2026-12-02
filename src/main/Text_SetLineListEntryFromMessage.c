#include "types.h"

extern void Msg_GetString(s32 messageId, s32 *textAddressOut, s32 *out2);
extern s32 Msg_MeasureMaxLineWidth(s32 messageId, s32 arg);
extern void Text_SetLineListEntry(void *displayInstance, void *displayNode, s32 encodedTextAddress, s32 glyphBuildArgument, s32 glyphPaletteIndex, s32 lineWidth);

void Text_SetLineListEntryFromMessage(void *displayInstance, void *displayNode, s32 messageId, s32 glyphPaletteIndex)
{
    s32 encodedTextAddress;
    s32 glyphBuildArgument;
    s32 lineWidth;
    Msg_GetString(messageId, &encodedTextAddress, &glyphBuildArgument);
    lineWidth = Msg_MeasureMaxLineWidth(messageId, glyphBuildArgument);
    Text_SetLineListEntry(displayInstance, displayNode, encodedTextAddress, glyphBuildArgument, glyphPaletteIndex, lineWidth);
}
