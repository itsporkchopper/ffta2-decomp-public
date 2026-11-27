#include "types.h"
extern u8 *data_021316b8[];
u8 *UiWindow_FindNumericWindowByKind(s32 a) {
    s32 i = 0;
    goto cond;
body:
    {
        u8 *p = data_021316b8[i];
        if (p != 0) {
            if (a == 6) return p;
            if (*(s32 *)(p + 0x7c) == a) return p;
        }
    }
    i++;
cond:
    if (i < 2) goto body;
    return 0;
}
