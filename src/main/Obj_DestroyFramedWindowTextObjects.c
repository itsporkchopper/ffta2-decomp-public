#include "obj_window.h"

extern void TextObject_DestroyById(s32 textObjectId);

#pragma opt_lifetimes off
void Obj_DestroyFramedWindowTextObjects(ObjFramedWindow *window)
{
    s32 i = 0;
    goto c1;
b1:
    if (window->primaryLineTextObjectIds[i] != -1) {
        TextObject_DestroyById(window->primaryLineTextObjectIds[i]);
        window->primaryLineTextObjectIds[i] = -1;
    }
    i++;
c1:
    if (i < 10) goto b1;
    i = 0;
    goto c2;
b2:
    if (window->secondaryLineTextObjectIds[i] != -1) {
        TextObject_DestroyById(window->secondaryLineTextObjectIds[i]);
        window->secondaryLineTextObjectIds[i] = -1;
    }
    i++;
c2:
    if (i < 10) goto b2;
}
