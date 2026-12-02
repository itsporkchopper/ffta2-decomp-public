#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

extern void Obj_SetTextVisibility(ObjWindow *window, s32 visible);
void Obj_SetTextVisibilityById(s32 objectId, s32 visible)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    Obj_SetTextVisibility(object, visible);
}
