#include "read_story.h"

#include "ram.h"

/* DSR = src/main/DualScreen3DRuntime.c; addresses: remaining.md section 4 */
enum {
    DUAL_CONTROL = 0x02131bb8,       /* gDualScreen3D (include/dual_screen_3d_state.h) */
    RENDERING = DUAL_CONTROL + 4,    /* effectRenderingEnabled */
    ENABLED = DUAL_CONTROL + 0x18,   /* dualScreenEnabled */
    STATUS = 0x0211e4b0,             /* gDualScreen3DEffectStatus: 3 while the task runs (DSR:400, :326) */
    /* the sub display's state: 8 once DSR:234 releases it for the effect
     * (MenuGraphics_ReleaseSubDisplayResourcesForDualScreen3D.c:2, :8) */
    SUB_DISPLAY_STATE = 0x02130188,
};

ScionPhase scion_phase(void)
{
    if (ui_read32(STATUS) != 3)
        return SCION_NONE;
    if (!ui_read32(ENABLED))
        return SCION_RESTORING; /* cleared at DSR:282, status 5 at :326 */
    if (ui_read32(RENDERING))
        return SCION_RUNNING;   /* DSR:251 */
    return ui_read32(SUB_DISPLAY_STATE) == 8 ? SCION_BLACK : SCION_FADING;
}
