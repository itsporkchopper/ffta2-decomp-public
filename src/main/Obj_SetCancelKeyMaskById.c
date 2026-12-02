#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);
void Obj_SetCancelKeyMaskById(s32 objectId, u16 cancelKeyMask)
{
    ((ObjListWindow *)Obj_FindById(objectId))->cancelButtonMask = cancelKeyMask;
}
