#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


extern void Obj_DestroyFramedWindowTextObjects(ObjWindow *window);
void Obj_ClearFramedWindowTextById(s32 objectId)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    if (object->kind != 1) return;
    Obj_DestroyFramedWindowTextObjects(object);
}
