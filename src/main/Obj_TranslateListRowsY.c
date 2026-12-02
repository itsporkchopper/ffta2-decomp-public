#include "obj_window.h"

extern void TextObject_TranslateArray(void *arr, u32 n, s32 xDelta, s32 yDelta);


void Obj_TranslateListRowsY(ObjListWindow *listWindow, s32 deltaY)
{
    TextObject_TranslateArray(listWindow->primaryRowTextObjects, listWindow->choiceCount, 0, deltaY);
    TextObject_TranslateArray(listWindow->secondaryRowTextObjects, listWindow->choiceCount, 0, deltaY);
}
