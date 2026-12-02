#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


extern void Obj_SetTextVisibility(ObjWindow *window, s32 visible);
void Obj_SetTextSuppressedById(s32 objectId, s32 suppressed)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    if (suppressed != 0) {
        object->controlFlags &= ~0x4;
        Obj_SetTextVisibility(object, 0);
        if (((object->controlFlags << 27) >> 31) == 1 && object->kind == 1) object->controlFlags &= ~0x10;
    } else {
        object->controlFlags |= 0x4;
        Obj_SetTextVisibility(object, 1);
        if (object->kind == 1) object->controlFlags |= 0x10;
    }
}
