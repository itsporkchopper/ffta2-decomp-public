#include "types.h"

void MenuWidget_GetIconGridCellSize(u8 *p, s16 *o)
{
    if (p == 0 || o == 0) {
        return;
    }
    o[0] = *(s16 *)(p + 0x90);
    o[1] = *(s16 *)(p + 0x92);
}
