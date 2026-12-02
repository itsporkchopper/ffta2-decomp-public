#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

typedef int TargetConfirmation(khdays_ref, khdays_ref, int, khdays_ref, khdays_ref,
                               uint32_t, uint32_t, int, int, uint32_t, int);

extern TargetConfirmation *khdays_route_Battle_RunAbilityTargetConfirmation;
extern TargetConfirmation khdays_impl_Battle_RunAbilityTargetConfirmation;
extern uint32_t MapCursor_GetMode(void);
extern void MapCursor_SetTilePosition(uint32_t x, uint32_t y);
extern int Battle_UsesAutomaticUnitCommandInput(uint32_t unit);

enum { FREE_TILE_CURSOR = 1, BATTLE_FLAGS = 0xc930, UNIT_HOVER_ENABLED = 1 };

static int confirm_with_cursor_restore(khdays_ref output, khdays_ref battle, int unit,
                                       khdays_ref actor, khdays_ref ability, uint32_t x,
                                       uint32_t y, int hover, int direction,
                                       uint32_t footprint, int input_unit)
{
    const uint32_t *flags = window_host(battle + BATTLE_FLAGS, sizeof(*flags));
    int can_restore = hover && !direction && !(uint16_t)footprint &&
                      (*flags & UNIT_HOVER_ENABLED) && MapCursor_GetMode() == FREE_TILE_CURSOR &&
                      !Battle_UsesAutomaticUnitCommandInput(input_unit);
    int confirmed = khdays_impl_Battle_RunAbilityTargetConfirmation(output, battle, unit, actor, ability, x, y,
                                                                     hover, direction, footprint, input_unit);

    /* The stock cancel path restores hover. Its early failure leaves it disabled. */
    if (can_restore && !confirmed && (*flags & UNIT_HOVER_ENABLED))
        MapCursor_SetTilePosition((uint8_t)x, (uint8_t)y);
    return confirmed;
}

void gameplay_install_restore_target_cursor(void)
{
    khdays_route_Battle_RunAbilityTargetConfirmation = confirm_with_cursor_restore;
}
