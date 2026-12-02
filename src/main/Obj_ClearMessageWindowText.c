#include "obj_window.h"

extern void Obj_DestroyMessageWindowTextObjects(ObjMessageWindow *window);
extern void Mem_FreeThunk(s32 ptr);

void Obj_ClearMessageWindowText(ObjMessageWindow *window)
{
    Obj_DestroyMessageWindowTextObjects(window);
    if (window->text.textBuffer == 0) return;
    if (window->text.ownsTextBuffer) {
        Mem_FreeThunk(window->text.textBuffer);
    }
    window->text.textBuffer = 0;
    window->text.textByteCount = 0;
    window->text.nextPageCursor = 0;
}
