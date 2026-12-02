#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

void Obj_SetScreenOverlayAlphaById(s32 objectId, u32 alpha)
{
    ObjWindow *object = Obj_FindById(objectId);
    if (object == 0) return;
    if (alpha < 1) alpha = 1;
    else if (alpha > 0x1f) alpha = 0x1f;
    object->screenOverlayAlpha = alpha;
}
