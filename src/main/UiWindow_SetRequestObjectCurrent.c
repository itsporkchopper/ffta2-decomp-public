#include "types.h"

extern void Obj_SetCurrentById(s32 objectId);
extern void Obj_ClearCurrentById(s32 objectId);

void UiWindow_SetRequestObjectCurrent(u8 *o, s32 flag)
{
    s32 v = -1;
    *(u32 *)(o + 0xa8) &= ~2;
    switch (o[0x80] - 0x80) {
    case 0:
        v = *(s32 *)(o + 0xf4);
        break;
    case 1:
        v = *(s32 *)(o + 0x100);
        break;
    case 2:
        v = *(s32 *)(o + 0xdc);
        break;
    case 3:
        v = *(s32 *)(o + 0xdc);
        break;
    }
    if (v == -1) return;
    if (flag) Obj_SetCurrentById(v);
    else Obj_ClearCurrentById(v);
}
