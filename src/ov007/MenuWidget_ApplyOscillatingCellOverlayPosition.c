#include "types.h"

void MenuWidget_ApplyOscillatingCellOverlayPosition(u8 *p)
{
    if (p == 0) {
        return;
    }
    *(s16 *)(p + 0x1c) = *(s16 *)(p + 0x84) + *(s16 *)(p + 0x88);
    *(s16 *)(p + 0x1e) = *(s16 *)(p + 0x86) + *(s16 *)(p + 0x8a);
}
