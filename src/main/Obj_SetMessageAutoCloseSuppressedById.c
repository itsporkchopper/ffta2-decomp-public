#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

void Obj_SetMessageAutoCloseSuppressedById(s32 objectId, s32 suppressed)
{
    ObjMessageWindow *messageWindow = (ObjMessageWindow *)Obj_FindById(objectId);
    if (suppressed != 0) messageWindow->autoCloseSuppressed = 1; else messageWindow->autoCloseSuppressed = 0;
}
