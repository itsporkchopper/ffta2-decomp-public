#include "obj_window.h"

extern void Obj_ClearCurrentById(s32);
void Obj_ClearCurrent(ObjWindow *object)
{
    if (object == 0) return;
    if (object->isCurrent != 1) return;
    Obj_ClearCurrentById(object->id);
}
