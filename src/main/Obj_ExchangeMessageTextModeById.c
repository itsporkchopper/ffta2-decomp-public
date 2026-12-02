#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

s32 Obj_ExchangeMessageTextModeById(s32 objectId, s32 revealDelayMode)
{
    ObjTextWindow *object = (ObjTextWindow *)Obj_FindById(objectId);
    s32 previousRevealDelayMode;
    previousRevealDelayMode = 0;
    if (object != 0) {
        switch (object->base.kind) {
        case 0:
            previousRevealDelayMode = object->text.revealDelayMode;
            object->text.revealDelayMode = revealDelayMode;
            break;
        case 1:
            previousRevealDelayMode = object->text.revealDelayMode;
            object->text.revealDelayMode = revealDelayMode;
            break;
        case 2:
            break;
        }
        return previousRevealDelayMode;
    }
    return previousRevealDelayMode;
}
