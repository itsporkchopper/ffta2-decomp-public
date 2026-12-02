#include "obj_window.h"

extern void TextObject_SetArrayX(void *arr, s32 n, s32 x);
extern void TextObject_TranslateArray(void *arr, s32 n, s32 xDelta, s32 yDelta);
extern void TextObject_SetIdArrayX(void *ids, s32 n, s32 x);

void Obj_SnapListWindowToTargetX(ObjListWindow *listWindow, s32 primaryTextXInset)
{
    TextObject_SetArrayX(listWindow->primaryRowTextObjects, listWindow->choiceCount, (s16)(listWindow->targetX + 0x10 + primaryTextXInset));
    TextObject_TranslateArray(listWindow->secondaryRowTextObjects, listWindow->choiceCount, (s16)(listWindow->targetX - listWindow->base.x), 0);
    TextObject_SetIdArrayX(&listWindow->extraTextObjectId, 1, (s16)(listWindow->targetX + 0xf));
    listWindow->base.x = listWindow->targetX;
}
