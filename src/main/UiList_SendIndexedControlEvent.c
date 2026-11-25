#include "types.h"

extern s32 UiObj_SendControlEvent(void *p, s32 a, s32 b);

s32 UiList_SendIndexedControlEvent(u8 *o, s32 x)
{
    u8 *p;
    s32 v;
    if (o != 0 && (p = *(u8 **)(o + 0x80)) != 0) {
        if (o == 0) {
            v = 0;
        } else {
            s32 a = *(s16 *)(o + 0xa8);
            s32 b = *(s16 *)(o + 0xa2);
            s32 c = *(s16 *)(o + 0xa6);
            s32 d = *(s16 *)(o + 0xa4);
            s32 e = *(s16 *)(o + 0x9e);
            v = e * (c + d) + (a + b);
        }
        return UiObj_SendControlEvent(p, x, v);
    }
    return 0;
}
