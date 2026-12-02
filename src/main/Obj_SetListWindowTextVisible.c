#include "obj_window.h"
typedef struct { u8 pad[0x20]; u8 visible : 1; } ListRowTextObjectView;
extern void TextObject_SetVisibleById(s32 textObjectId, s32 visible);
void Obj_SetListWindowTextVisible(ObjListWindow *listWindow, u8 visibilityBitValue)
{
    s32 i;
    if (listWindow->base.drawEnabled == 0 && visibilityBitValue == 1) return;
    i = 0;
    goto cond;
body:
    if (listWindow->primaryRowTextObjects[i] != 0) ((ListRowTextObjectView *)listWindow->primaryRowTextObjects[i])->visible = visibilityBitValue;
    if (listWindow->secondaryRowTextObjects[i] != 0) ((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[i])->visible = visibilityBitValue;
    i++;
cond:
    if (i < listWindow->choiceCount) goto body;
    TextObject_SetVisibleById(listWindow->extraTextObjectId, visibilityBitValue);
}
