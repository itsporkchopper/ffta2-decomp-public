#include "types.h"

extern void MenuWidget_GetIconGridCellRectangle(u8 *o, s32 idx, s16 *out);

void MenuWidget_GetSelectedIconGridCellCenter(u8 *o, s16 *out)
{
    s16 t[4];
    u8 *p;
    s32 idx;
    if (o != 0 && out != 0) {
        p = *(u8 **)(o + 0x88);
        if (p == 0) {
            idx = 0;
        } else {
            idx = *(s16 *)(p + 0x9e) * (*(s16 *)(p + 0xa6) + *(s16 *)(p + 0xa4)) + (*(s16 *)(p + 0xa8) + *(s16 *)(p + 0xa2));
        }
        MenuWidget_GetIconGridCellRectangle(o, idx, t);
        out[0] = t[0] + *(s16 *)(o + 0x90) / 2;
        out[1] = t[1] + *(s16 *)(o + 0x92) / 2;
    }
}
