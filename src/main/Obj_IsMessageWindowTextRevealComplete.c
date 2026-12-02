#include "obj_window.h"

extern s32 TextObject_IsRevealCompleteById(s32 textObjectId);

s32 Obj_IsMessageWindowTextRevealComplete(ObjMessageWindow *window)
{
    s32 i = 0;
    goto cond;
body:
    if (window->lineTextObjectIds[i] != -1) {
        if (TextObject_IsRevealCompleteById(window->lineTextObjectIds[i]) == 0) return 0;
    }
    i++;
cond:
    if (i < 3) goto body;
    return 1;
}
