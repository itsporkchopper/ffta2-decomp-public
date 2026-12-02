#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


s32 Obj_GetStateById(s32 windowId)
{
    ObjWindow *object = Obj_FindById(windowId);
    if (object != 0) return object->statusCode;
    return 6;
}
