#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

extern void Obj_SetUpdateEnabled(ObjWindow *object, s32 updateEnabled);
extern void Obj_SetDrawEnabled(ObjWindow *object, s32 drawEnabled);
extern void Obj_RequestOpen(ObjWindow *object);
void Obj_RequestOpenById(s32 objectId)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    Obj_SetUpdateEnabled(object, 1);
    Obj_SetDrawEnabled(object, 1);
    Obj_RequestOpen(object);
}
