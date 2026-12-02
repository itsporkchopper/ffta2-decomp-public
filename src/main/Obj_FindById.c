#include "obj_window.h"
extern ObjWindowManager gObjManager;

ObjWindow *Obj_FindById(s32 objectId)
{
    ObjWindow *object = gObjManager.objectList->head;
    goto cond;
body:
    if (objectId == object->id) return object;
    object = object->next;
cond:
    if (object != 0) goto body;
    return 0;
}
