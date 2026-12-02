#include "types.h"

extern s32 Obj_GetStateById(s32 windowId);
extern s32 Obj_RequestCloseById(s32 windowId);

s32 Obj_RequestCloseIfNeeded(s32 windowId)
{
    s32 windowState;
    if (windowId == -1) {
        return windowId;
    }
    windowState = Obj_GetStateById(windowId);
    if (windowState != 4 && windowState != 5 && windowState != 6) {
        goto go;
    }
    return windowState;
go:
    return Obj_RequestCloseById(windowId);
}
