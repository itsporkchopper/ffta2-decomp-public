#include "obj_window.h"
extern ObjWindowManager gObjManager;
extern ObjWindow *Obj_FindById(s32 objectId);


void Obj_ClearCurrentById(s32 objectId)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    object->controlFlags &= ~0x10;
    if (object == gObjManager.currentObject) gObjManager.currentObject = 0;
}
