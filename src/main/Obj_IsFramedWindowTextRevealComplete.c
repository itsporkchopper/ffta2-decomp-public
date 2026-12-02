#include "obj_window.h"

extern s32 TextObject_IsRevealCompleteById(s32 textObjectId);

s32 Obj_IsFramedWindowTextRevealComplete(ObjFramedWindow *window)
{
    s32 i = 0;
    goto cond;
body:
    if (window->primaryLineTextObjectIds[i] != -1) {
        if (TextObject_IsRevealCompleteById(window->primaryLineTextObjectIds[i]) == 0) return 0;
    }
    i++;
cond:
    if (i < 10) goto body;
    return 1;
}
