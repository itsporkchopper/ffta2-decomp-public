#include "types.h"

extern s32 UiWindow_GetRequestObjectId(u8 *o);
extern u32 UiWindow_GetRequestLifecycleCode(u8 *o, s32 v);

u32 UiWindow_QueryRequestLifecycleCode(u8 *o)
{
    if (o == 0) return 0;
    switch (o[0x80] - 0x80) {
    case 0: case 1: case 2: case 3: case 4:
        return UiWindow_GetRequestLifecycleCode(o, UiWindow_GetRequestObjectId(o));
    }
    return 0;
}
