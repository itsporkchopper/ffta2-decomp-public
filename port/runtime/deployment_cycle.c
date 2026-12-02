#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern int32_t khdays_impl_ScriptBuiltin_ScrollUnitStripFromPadMasks(khdays_ref vm, uint32_t id);
extern int32_t (*khdays_route_ScriptBuiltin_ScrollUnitStripFromPadMasks)(khdays_ref vm, uint32_t id);
extern void ScriptVm_ReadArguments(khdays_ref arguments);
extern uint32_t Scene_GetCurrentId(void);
extern uint32_t Scene_GetSubmode(void);
extern khdays_ref Battle_GetContext(void);
extern uint32_t Pad_GetHeld(void);
extern uint32_t Touch_GetFlags(void);
extern int MenuGraphics_IsSubDisplayStateSeven(void);
extern int MenuGraphics_GetUnitStripState(void);
extern int32_t MenuGraphics_GetSelectedUnit(void);
extern uint32_t MenuGraphics_FindNextUnmarkedUnitStripUnit(void);
extern int32_t MenuGraphics_RequestUnitSelection(int32_t unit);

enum {
    BATTLE_SCENE = 2, DEPLOYMENT_SUBMODE = 0, DEPLOYMENT_STRIP = 1, IDLE_STRIP = 1,
    STRIP_DISPLAY_MODE = 0x02130be6, STRIP_FLAGS = 0x02130d74, STRIP_SCROLLING_ENABLED = 0x10,
    BATTLE_SCRIPT_VM = 0xc910, SCROLL_BUILTIN = 0x126, SCROLL_MASK_FORMAT = 0x0211c580,
    SELECT_BUTTON = 4, SHOULDER_BUTTONS = 0x300,
};

static int deployment_picker_active(khdays_ref vm)
{
    if (!vm || Scene_GetCurrentId() != BATTLE_SCENE || Scene_GetSubmode() != DEPLOYMENT_SUBMODE ||
        !MenuGraphics_IsSubDisplayStateSeven() || MenuGraphics_GetUnitStripState() != IDLE_STRIP ||
        *(const uint8_t *)window_host(STRIP_DISPLAY_MODE, 1) != DEPLOYMENT_STRIP ||
        !(*(const uint32_t *)window_host(STRIP_FLAGS, 4) & STRIP_SCROLLING_ENABLED))
        return 0;

    khdays_ref battle = Battle_GetContext();
    return battle && *(const khdays_ref *)window_host(battle + BATTLE_SCRIPT_VM, 4) == vm;
}

static int32_t scroll_deployment_strip(khdays_ref vm, uint32_t id)
{
    int32_t result = khdays_impl_ScriptBuiltin_ScrollUnitStripFromPadMasks(vm, id);
    if (id != SCROLL_BUILTIN || Pad_GetHeld() != SELECT_BUTTON || Touch_GetFlags() || !deployment_picker_active(vm))
        return result;

    int32_t pressed = 0, repeated = 0;
    khdays_ref arguments[] = {vm, SCROLL_MASK_FORMAT, khdays_reference(&pressed), khdays_reference(&repeated)};
    ScriptVm_ReadArguments(khdays_reference(arguments));
    if (pressed == SELECT_BUTTON && !(repeated & SHOULDER_BUTTONS)) {
        /* Reuse the same unmarked-roster search used after an ordinary placement. */
        uint32_t next = MenuGraphics_FindNextUnmarkedUnitStripUnit();
        if (next && next != (uint32_t)MenuGraphics_GetSelectedUnit())
            MenuGraphics_RequestUnitSelection(next);
    }
    return result;
}

void gameplay_install_cycle_unplaced_deployment_units(void)
{
    khdays_route_ScriptBuiltin_ScrollUnitStripFromPadMasks = scroll_deployment_strip;
}
