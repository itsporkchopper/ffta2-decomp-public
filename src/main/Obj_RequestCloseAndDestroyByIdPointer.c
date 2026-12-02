#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


extern void Obj_RequestClose(ObjWindow *window);
void Obj_RequestCloseAndDestroyByIdPointer(s32 *objectIdInOut)
{
    ObjWindow *object = Obj_FindById(*objectIdInOut);
    if (object == 0) return;
    Obj_RequestClose(object);
    object->destroyWhenClosed = 1;
    object->closeDestroyObjectIdInOut = (s32)objectIdInOut;
}
