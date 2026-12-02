#include "gameplay_qol.h"
#include "battle_cursor_input.h"

#include <stdint.h>

#include "window.h"

extern int (*khdays_route_Battle_ApplyTouchConfirmCancel)(int pressed);
extern int khdays_impl_Battle_ApplyTouchConfirmCancel(int pressed);
extern uint32_t Pad_GetHeld(void);
extern uint32_t MapCursor_GetMode(void);
extern int Map_IsInitialized(void);
extern uint32_t Battle_GetContext(void);
extern uint32_t Battle_GetContextUnit(void);
extern int Battle_UsesAutomaticUnitCommandInput(uint32_t unit);
extern void Unit_GetTilePosition(uint32_t unit, khdays_ref x, khdays_ref y);
extern void MapCursor_SetTilePosition(uint32_t x, uint32_t y);

enum { Y_BUTTON = 0x800, FREE_TILE_CURSOR = 1 };

static int snap_cursor;
static void (*tile_input_listener)(int pressed, int buttons);

static int apply_tile_input_shortcuts(int pressed)
{
    int buttons = khdays_impl_Battle_ApplyTouchConfirmCancel(pressed);
    if (tile_input_listener)
        tile_input_listener(pressed, buttons);
    /* This input helper is used by the manual Move and ability tile pickers. */
    if (!snap_cursor || pressed != Y_BUTTON || buttons != Y_BUTTON || Pad_GetHeld() != Y_BUTTON ||
        MapCursor_GetMode() != FREE_TILE_CURSOR || !Map_IsInitialized() || !Battle_GetContext())
        return buttons;

    uint32_t unit = Battle_GetContextUnit();
    if (unit && !Battle_UsesAutomaticUnitCommandInput(unit)) {
        uint8_t x = UINT8_MAX, y = UINT8_MAX;
        Unit_GetTilePosition(unit, khdays_reference(&x), khdays_reference(&y));
        if (x != UINT8_MAX && y != UINT8_MAX)
            MapCursor_SetTilePosition(x, y);
    }
    return buttons;
}

void gameplay_install_snap_battle_cursor_to_unit(void)
{
    snap_cursor = 1;
    khdays_route_Battle_ApplyTouchConfirmCancel = apply_tile_input_shortcuts;
}

void gameplay_install_tile_input_listener(void (*listener)(int, int))
{
    tile_input_listener = listener;
    khdays_route_Battle_ApplyTouchConfirmCancel = apply_tile_input_shortcuts;
}
