#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

extern void Obj_RequestClose(ObjWindow *window);
void Obj_RequestCloseById(s32 windowId)
{
    ObjWindow *window = Obj_FindById(windowId);
    if (window == 0) return;
    Obj_RequestClose(window);
}
