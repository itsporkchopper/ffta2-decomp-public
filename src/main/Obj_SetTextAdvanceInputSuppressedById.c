#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

void Obj_SetTextAdvanceInputSuppressedById(s32 objectId, u32 suppressionBitValue)
{
    ObjTextWindow *window = (ObjTextWindow *)Obj_FindById(objectId);
    if (window == 0) return;
    switch (window->base.kind) {
    case 0: window->text.textAdvanceInputSuppressed = suppressionBitValue; break;
    case 1: window->text.textAdvanceInputSuppressed = suppressionBitValue; break;
    case 2: break;
    }
}
