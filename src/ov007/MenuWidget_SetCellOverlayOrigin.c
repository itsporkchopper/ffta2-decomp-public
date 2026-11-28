#include "types.h"

extern void MenuWidget_ApplyCellOverlayPosition(u8 *cellOverlay);

void MenuWidget_SetCellOverlayOrigin(u8 *cellOverlay, s16 originX, s16 originY)
{
    if (cellOverlay == 0) {
        return;
    }
    *(s16 *)(cellOverlay + 0x88) = originX;
    *(s16 *)(cellOverlay + 0x8a) = originY;
    MenuWidget_ApplyCellOverlayPosition(cellOverlay);
}
