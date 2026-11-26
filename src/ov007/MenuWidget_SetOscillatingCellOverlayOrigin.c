#include "types.h"

extern void MenuWidget_ApplyOscillatingCellOverlayPosition(u8 *p);

void MenuWidget_SetOscillatingCellOverlayOrigin(u8 *p, s16 a, s16 b)
{
    if (p == 0) {
        return;
    }
    *(s16 *)(p + 0x88) = a;
    *(s16 *)(p + 0x8a) = b;
    MenuWidget_ApplyOscillatingCellOverlayPosition(p);
}
