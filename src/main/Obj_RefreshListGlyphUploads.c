#include "obj_window.h"

extern s32 Text_BuildGlyphUpload(s32 destination, s32 encodedText, s32 unused, s32 immediateUpload);

typedef struct {
    u8 pad0[0x14];
    s32 glyphTextureAddress;
    s32 glyphUploadBuffer;
    u8 pad1[0x11c - 0x1c];
    s32 textBuffer;
    u8 pad2[0x148 - 0x120];
    u32 f148;
} ListRowGlyphUploadTextObjectPrefixView;


#pragma opt_lifetimes off
#pragma opt_propagation off
void Obj_RefreshListGlyphUploads(ObjListWindow *listWindow)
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
                primaryTextObject->glyphUploadBuffer = Text_BuildGlyphUpload(primaryGlyphTextureAddress, primaryTextObject->textBuffer, listWindow->base.unk_198, 0);
                primaryTextObject->f148 |= 0x80;
            }
            if (secondaryGlyphTextureAddress != -1 && secondaryTextObject != 0) {
                secondaryTextObject->glyphTextureAddress = secondaryGlyphTextureAddress;
                secondaryTextObject->glyphUploadBuffer = Text_BuildGlyphUpload(secondaryGlyphTextureAddress, secondaryTextObject->textBuffer, listWindow->base.unk_198, 0);
                secondaryTextObject->f148 |= 0x80;
            }
        }
    }
    rowIndex++;
cond:
    if (rowIndex < listWindow->choiceCount) goto body;
}
