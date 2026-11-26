#include "types.h"

void MenuWidget_ApplyOscillatingCellOverlayPosition(u8 *window)
{
    if (window == 0) {
        return;
    }
    *(s16 *)(window + 0x1c) = *(s16 *)(window + 0x84) + *(s16 *)(window + 0x88);
    *(s16 *)(window + 0x1e) = *(s16 *)(window + 0x86) + *(s16 *)(window + 0x8a);
}
