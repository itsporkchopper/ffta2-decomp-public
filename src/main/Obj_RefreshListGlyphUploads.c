#include "types.h"

extern s32 Text_BuildGlyphUpload(s32 destination, s32 encodedText, s32 c, s32 immediateUpload);

typedef struct {
    u8 pad0[0x14];
    s32 glyphTextureAddress;
    s32 glyphUploadBuffer;
    u8 pad1[0x11c - 0x1c];
    s32 textBuffer;
    u8 pad2[0x148 - 0x120];
    u32 f148;
} ListRowGlyphUploadTextObjectPrefixView;

typedef struct {
    u8 pad0[0x198];
    s32 f198;
    u8 pad1[0x274 - 0x19c];
    ListRowGlyphUploadTextObjectPrefixView *primaryRowTextObjects[0x80];
    ListRowGlyphUploadTextObjectPrefixView *secondaryRowTextObjects[0x80];
    u8 pad2[0x68c - 0x674];
    u8 choiceCount;
    u8 visibleChoiceRowCount;
    u8 selectedChoice;
    u8 selectionRowWithinView;
    u8 pad3[0x81c - 0x690];
    s32 *rowGlyphDestinations;
} ListGlyphUploadWindowPrefixView;

#pragma opt_lifetimes off
#pragma opt_propagation off
void Obj_RefreshListGlyphUploads(ListGlyphUploadWindowPrefixView *listWindow)
{
    s32 firstBufferedRow, rowIndex;
    s32 firstVisibleRow = listWindow->selectedChoice - listWindow->selectionRowWithinView;
    s32 lastBufferedRow = firstVisibleRow + listWindow->visibleChoiceRowCount;
    rowIndex = 0;
    firstBufferedRow = firstVisibleRow - 1;
    goto cond;
body:
    {
        ListRowGlyphUploadTextObjectPrefixView *primaryTextObject = listWindow->primaryRowTextObjects[rowIndex];
        ListRowGlyphUploadTextObjectPrefixView *secondaryTextObject = listWindow->secondaryRowTextObjects[rowIndex];
        if (rowIndex >= firstBufferedRow && rowIndex <= lastBufferedRow) {
            s32 uploadSlotIndex = rowIndex - firstBufferedRow;
            s32 primaryGlyphTextureAddress = listWindow->rowGlyphDestinations[uploadSlotIndex];
            s32 uploadColumnStride = listWindow->visibleChoiceRowCount + 2;
            s32 secondaryGlyphTextureAddress = listWindow->rowGlyphDestinations[uploadColumnStride + uploadSlotIndex];
            if (primaryGlyphTextureAddress != -1 && primaryTextObject != 0) {
                primaryTextObject->glyphTextureAddress = primaryGlyphTextureAddress;
                primaryTextObject->glyphUploadBuffer = Text_BuildGlyphUpload(primaryGlyphTextureAddress, primaryTextObject->textBuffer, listWindow->f198, 0);
                primaryTextObject->f148 |= 0x80;
            }
            if (secondaryGlyphTextureAddress != -1 && secondaryTextObject != 0) {
                secondaryTextObject->glyphTextureAddress = secondaryGlyphTextureAddress;
                secondaryTextObject->glyphUploadBuffer = Text_BuildGlyphUpload(secondaryGlyphTextureAddress, secondaryTextObject->textBuffer, listWindow->f198, 0);
                secondaryTextObject->f148 |= 0x80;
            }
        }
    }
    rowIndex++;
cond:
    if (rowIndex < listWindow->choiceCount) goto body;
}
