#include "obj_window.h"
extern ObjWindowManager gObjManager;
extern ObjWindow *Obj_FindById(s32 objectId);


void Obj_SetCurrentById(s32 objectId)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    if (gObjManager.currentObject != 0) gObjManager.currentObject->controlFlags &= ~0x10;
    gObjManager.currentObject = object;
    object->controlFlags |= 0x10;
}
