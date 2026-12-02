#include "obj_window.h"

extern void TextObject_DestroyById(s32 textObjectId);

void Obj_DestroyMessageWindowTextObjects(ObjMessageWindow *window)
{
    s32 i = 0;
    goto cond;
body:
    if (window->lineTextObjectIds[i] != -1) {
        TextObject_DestroyById(window->lineTextObjectIds[i]);
        window->lineTextObjectIds[i] = -1;
    }
    i++;
cond:
    if (i < 3) goto body;
}
