#include "menu_widget_kinds.h"

extern u8 gMenuWidgetCellOverlayPhasePeriods[];
extern const s16 gFxSinCosTable[];
extern u32 _s32_div_f(u32 numerator, u32 denominator);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);

void MenuWidget_UpdateCellOverlayOscillation(MenuWidgetOscillatingCellOverlay *cellOverlay)
{
    u32 phasePeriod;
    u16 angle;
    s32 sineFx12;
    UiElement *oscillatingElement;
    phasePeriod = gMenuWidgetCellOverlayPhasePeriods[cellOverlay->oscillationPhase];
    switch (cellOverlay->oscillationPhase) {
    case MENU_WIDGET_CELL_OVERLAY_PHASE_RISE:
        angle = _s32_div_f(cellOverlay->oscillationFrame << 14, phasePeriod);
        break;
    case MENU_WIDGET_CELL_OVERLAY_PHASE_FALL:
        angle = _s32_div_f((phasePeriod - cellOverlay->oscillationFrame) << 14, phasePeriod);
        break;
    case MENU_WIDGET_CELL_OVERLAY_PHASE_REST:
        angle = 0;
        break;
    }
    sineFx12 = ((const volatile s16 *)gFxSinCosTable)[(angle >> 4) * 2];
    oscillatingElement = UiElement_FindById(&cellOverlay->widget.object.elementStorage, 0);
    oscillatingElement->y = cellOverlay->elementBaseY + ((sineFx12 << 2) / 4096);
    if (++cellOverlay->oscillationFrame >= phasePeriod) {
        cellOverlay->oscillationFrame = 0;
        if (++cellOverlay->oscillationPhase == MENU_WIDGET_CELL_OVERLAY_PHASE_COUNT) {
            cellOverlay->oscillationPhase = 0;
        }
    }
}
