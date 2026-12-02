#pragma opt_common_subs off
#include "obj_window.h"
typedef struct { s16 positionX; s16 positionY; u32 positionZ; u32 revealDelay; u32 textOrFormattedValue; u8 pad[0x140]; u8 polygonAlpha; u8 p1; s16 vertexColor; u8 p2[8]; u8 visible : 1; u8 initialTextBufferOwned : 1; u8 p3[3]; } ListRowTextParametersView;
typedef struct { u8 p0[0xa]; s16 positionX; s16 positionY; u8 p1[2]; u32 positionZ; u8 p2[8]; u32 revealDelay; u8 visible : 1; } ListRowTextObjectView;
extern ObjWindow *Obj_FindById(s32 objectId);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void TextObject_DestroyThunk(void *textObject);
extern void *TextObject_CreateFromParametersThunk(ListRowTextParametersView *parameters);
extern void Obj_RefreshListGlyphUploads(ObjListWindow *listWindow);
void Obj_ReplaceListRowTextById(s32 objectId, u32 rowIndex, u32 rowText, s32 replaceSecondaryText)
{
    ObjListWindow *listWindow;
    ListRowTextParametersView textParameters;
    ListRowTextObjectView *oldTextObject;
    listWindow = (ObjListWindow *)Obj_FindById(objectId);
    MI_CpuFill8(&textParameters, 0, 0x160);
    textParameters.visible = 1;
    textParameters.polygonAlpha = 0x1f;
    textParameters.vertexColor = 0x7fff;
    if (rowIndex >= listWindow->choiceCount) rowIndex = 0;
    if (replaceSecondaryText) {
        oldTextObject = (ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex];
        textParameters.positionX = oldTextObject->positionX;
        textParameters.positionY = oldTextObject->positionY;
        textParameters.positionZ = oldTextObject->positionZ;
        textParameters.revealDelay = oldTextObject->revealDelay;
        textParameters.textOrFormattedValue = rowText;
        textParameters.visible = oldTextObject->visible;
        textParameters.initialTextBufferOwned = 0;
        TextObject_DestroyThunk(listWindow->secondaryRowTextObjects[rowIndex]);
        listWindow->secondaryRowTextObjects[rowIndex] = TextObject_CreateFromParametersThunk(&textParameters);
    } else {
        oldTextObject = (ListRowTextObjectView *)listWindow->primaryRowTextObjects[rowIndex];
        textParameters.positionX = oldTextObject->positionX;
        textParameters.positionY = oldTextObject->positionY;
        textParameters.positionZ = oldTextObject->positionZ;
        textParameters.textOrFormattedValue = rowText;
        textParameters.initialTextBufferOwned = 0;
        TextObject_DestroyThunk(listWindow->primaryRowTextObjects[rowIndex]);
        listWindow->primaryRowTextObjects[rowIndex] = TextObject_CreateFromParametersThunk(&textParameters);
    }
    Obj_RefreshListGlyphUploads(listWindow);
}
