#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

s32 Obj_GetMessageTextStateById(s32 objectId)
{
    ObjTextWindow *object = (ObjTextWindow *)Obj_FindById(objectId);
    if (object != 0) {
        switch (object->base.kind) {
        case 0: return object->text.state;
        case 1: return object->text.state;
        default: break;
        }
    }
    return 9;
}
