#include "obj_window.h"

extern void Obj_DestroyFramedWindowTextObjects(ObjFramedWindow *window);
extern void Mem_FreeThunk(s32 ptr);

void Obj_ClearFramedWindowText(ObjFramedWindow *window)
{
    Obj_DestroyFramedWindowTextObjects(window);
    if (window->text.textBuffer != 0) {
        if (window->text.ownsTextBuffer) {
            Mem_FreeThunk(window->text.textBuffer);
        }
        window->text.textBuffer = 0;
        window->text.textByteCount = 0;
        window->text.nextPageCursor = 0;
    }
    window->text.state = 6;
}
