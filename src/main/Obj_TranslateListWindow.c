#include "obj_window.h"

extern void TextObject_TranslateArray(void *textObjects, u32 textObjectCount, s32 xDelta, s32 yDelta);
extern void TextObject_TranslateIdArray(void *textObjectIds, u32 textObjectIdCount, s32 xDelta, s32 yDelta);


void Obj_TranslateListWindow(ObjListWindow *listWindow, s32 deltaX, s32 deltaY)
{
    listWindow->base.x = listWindow->base.x + deltaX;
    listWindow->base.y = listWindow->base.y + deltaY;
    TextObject_TranslateArray(listWindow->primaryRowTextObjects, listWindow->choiceCount, deltaX, deltaY);
    TextObject_TranslateArray(listWindow->secondaryRowTextObjects, listWindow->choiceCount, deltaX, deltaY);
    TextObject_TranslateIdArray(&listWindow->extraTextObjectId, 1, deltaX, deltaY);
}
