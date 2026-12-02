#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);
u16 Obj_GetLastChoiceKeyMaskById(s32 objectId)
{
    return ((ObjListWindow *)Obj_FindById(objectId))->lastChoiceKeyMask;
}
