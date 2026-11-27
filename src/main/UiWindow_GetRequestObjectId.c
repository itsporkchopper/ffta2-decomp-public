#include "types.h"

s32 UiWindow_GetRequestObjectId(u8 *o)
{
    s32 v = -1;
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
    return v;
}
