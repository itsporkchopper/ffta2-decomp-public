#include "obj_window.h"

extern void TextObject_SetVisibleById(s32 textObjectId, s32 visible);

void Obj_SetMessageWindowTextVisible(ObjMessageWindow *window, s32 visible)
{
    s32 i;
    if (window->base.drawEnabled == 0 && visible == 1) return;
    i = 0;
    goto cond;
body:
    if (window->lineTextObjectIds[i] != -1) {
        TextObject_SetVisibleById(window->lineTextObjectIds[i], visible);
    }
    i++;
cond:
    if (i < 3) goto body;
}
