#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);


extern void Obj_ClearMessageWindowText(ObjWindow *window);
extern void Obj_ClearFramedWindowText(ObjWindow *window);
void Obj_ClearWindowTextById(s32 objectId)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    switch (object->kind) {
    case 0: Obj_ClearMessageWindowText(object); break;
    case 1: Obj_ClearFramedWindowText(object); break;
    }
}
