#include "types.h"

extern s32 Obj_GetStateById(void);
extern s32 Obj_RequestCloseById(s32 a);

s32 Obj_RequestCloseIfNeeded(s32 a)
{
    s32 r;
    if (a == -1) {
        return a;
    }
    r = Obj_GetStateById();
    if (r != 4 && r != 5 && r != 6) {
        goto go;
    }
    return r;
go:
    return Obj_RequestCloseById(a);
}
