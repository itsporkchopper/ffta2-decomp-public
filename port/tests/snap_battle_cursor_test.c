#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum { BATTLE = 0x200, UNIT = 0x300, Y_BUTTON = 0x800 };
static uint32_t mode = 1, held = Y_BUTTON;
static uint32_t current_unit = UNIT, current_battle = BATTLE;
static uint8_t unit_x = 4, unit_y = 7, cursor_x, cursor_y;
static void *outputs[2];
static unsigned reference_count;
static int pressed = Y_BUTTON, touch_buttons;
static int map_ready = 1, automatic, stock_calls, snaps;

khdays_ref khdays_reference(const void *pointer)
{
    assert(reference_count < 2);
    outputs[reference_count++] = (void *)pointer;
    return reference_count;
}

uint32_t Pad_GetHeld(void)
{
    return held;
}

uint32_t MapCursor_GetMode(void)
{
    return mode;
}

int Map_IsInitialized(void)
{
    return map_ready;
}

uint32_t Battle_GetContext(void)
{
    return current_battle;
}

uint32_t Battle_GetContextUnit(void)
{
    assert(current_battle);
    return current_unit;
}

int Battle_UsesAutomaticUnitCommandInput(uint32_t unit)
{
    assert(unit == UNIT);
    return automatic;
}

void Unit_GetTilePosition(uint32_t unit, khdays_ref x, khdays_ref y)
{
    assert(unit == UNIT && x && y && x != y && reference_count == 2);
    *(uint8_t *)outputs[x - 1] = unit_x;
    *(uint8_t *)outputs[y - 1] = unit_y;
}

void MapCursor_SetTilePosition(uint32_t x, uint32_t y)
{
    assert(stock_calls == 1);
    cursor_x = x;
    cursor_y = y;
    ++snaps;
}

int khdays_impl_Battle_ApplyTouchConfirmCancel(int buttons)
{
    assert(buttons == pressed);
    ++stock_calls;
    return buttons | touch_buttons;
}

int (*khdays_route_Battle_ApplyTouchConfirmCancel)(int) = khdays_impl_Battle_ApplyTouchConfirmCancel;

static void update(int expected_snaps)
{
    cursor_x = 9;
    cursor_y = 4;
    snaps = stock_calls = 0;
    reference_count = 0;
    assert(khdays_route_Battle_ApplyTouchConfirmCancel(pressed) == (pressed | touch_buttons));
    assert(stock_calls == 1 && snaps == expected_snaps);
    assert(cursor_x == (expected_snaps ? 4 : 9) && cursor_y == (expected_snaps ? 7 : 4));
}

int main(void)
{
    update(0);
    gameplay_install_snap_battle_cursor_to_unit();
    update(1);

    mode = 4;
    update(0);
    mode = 1;
    touch_buttons = 2;
    update(0);
    touch_buttons = 0;

    held = Y_BUTTON | 1;
    update(0);
    held = Y_BUTTON;
    pressed = 0;
    update(0);
    pressed = Y_BUTTON;
    map_ready = 0;
    update(0);
    map_ready = 1;

    current_battle = 0;
    update(0);
    current_battle = BATTLE;
    current_unit = 0;
    update(0);
    current_unit = UNIT;
    automatic = 1;
    update(0);
    automatic = 0;
    unit_x = UINT8_MAX;
    update(0);
    puts("snap battle cursor: OK");
    return 0;
}
