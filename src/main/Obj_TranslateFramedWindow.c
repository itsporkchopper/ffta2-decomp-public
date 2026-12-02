#include "obj_window.h"

extern void TextObject_TranslateIdArray(s16 *ids, s32 n, s32 dx, s32 dy);

void Obj_TranslateFramedWindow(ObjFramedWindow *window, s32 deltaX, s32 deltaY)
{
    s16 activeTextObjectIds[10];
    u8 activeTextObjectCount = 0;
    s32 i = 0;
    window->base.x += deltaX;
    window->base.y += deltaY;
    goto cond;
body:
    {
        s16 textObjectId = window->primaryLineTextObjectIds[i];
        if (textObjectId != -1) {
            activeTextObjectIds[activeTextObjectCount++] = textObjectId;
        }
    }
    i++;
cond:
    if (i < 10) goto body;
    TextObject_TranslateIdArray(activeTextObjectIds, activeTextObjectCount, deltaX, deltaY);
}
