#include "types.h"

extern u8 gMenuWidgetCellOverlayPhasePeriods[];
extern s16 gFxSinCosFirstQuadrantView[];
extern u32 _s32_div_f(u32 numerator, u32 denominator);
extern u8 *UiElement_FindById(u8 *elementStorage, u32 elementId);

void MenuWidget_UpdateCellOverlayOscillation(u8 *cellOverlay)
{
    u32 phasePeriod;
    u16 angle;
    s32 sineFx12;
    u8 *oscillatingElement;
    phasePeriod = gMenuWidgetCellOverlayPhasePeriods[cellOverlay[0xbc]];
    switch (cellOverlay[0xbc]) {
    case 0:
        angle = _s32_div_f(cellOverlay[0xbd] << 14, phasePeriod);
        break;
    case 1:
        angle = _s32_div_f((phasePeriod - cellOverlay[0xbd]) << 14, phasePeriod);
        break;
    case 2:
        angle = 0;
        break;
    }
    sineFx12 = gFxSinCosFirstQuadrantView[(angle >> 4) * 2];
    oscillatingElement = UiElement_FindById(cellOverlay + 0x24, 0);
    *(s16 *)(oscillatingElement + 0xe) = *(s16 *)(cellOverlay + 0xba) + ((sineFx12 << 2) / 4096);
    if (++cellOverlay[0xbd] >= phasePeriod) {
        cellOverlay[0xbd] = 0;
        if (++cellOverlay[0xbc] == 3) {
            cellOverlay[0xbc] = 0;
        }
    }
}
