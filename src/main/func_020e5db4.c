#include "types.h"

extern s32 UiWindow_GetRequestObjectId(u8 *o);
extern u32 func_020e1c44(u8 *o, s32 v);

u32 func_020e5db4(u8 *o)
{
    if (o == 0) return 0;
    switch (o[0x80] - 0x80) {
    case 0: case 1: case 2: case 3: case 4:
        return func_020e1c44(o, UiWindow_GetRequestObjectId(o));
    }
    return 0;
}
