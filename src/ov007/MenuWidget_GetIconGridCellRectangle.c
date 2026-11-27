#include "types.h"

void MenuWidget_GetIconGridCellRectangle(u8 *p, s32 v, s16 *o)
{
    if (p == 0 || o == 0) {
        return;
    }
    o[0] = *(s16 *)(p + 0x90) * (v % 20);
    o[0] = o[0] + *(s16 *)(p + 0x8c);
    o[2] = o[0] + *(s16 *)(p + 0x90);
    o[1] = *(s16 *)(p + 0x92) * (v / 20);
    o[1] = o[1] + *(s16 *)(p + 0x8e);
    o[3] = o[1] + *(s16 *)(p + 0x92);
}
