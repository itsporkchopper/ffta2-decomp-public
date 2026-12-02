#include "types.h"

s32 UiWindow_GetRequestObjectId(u8 *requestWindow)
{
    s32 objectId = -1;
    switch (requestWindow[0x80] - 0x80) {
    case 0:
        objectId = *(s32 *)(requestWindow + 0xf4);
        break;
    case 1:
        objectId = *(s32 *)(requestWindow + 0x100);
        break;
    case 2:
        objectId = *(s32 *)(requestWindow + 0xdc);
        break;
    case 3:
        objectId = *(s32 *)(requestWindow + 0xdc);
        break;
    }
    return objectId;
}
