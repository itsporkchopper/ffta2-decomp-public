#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    OUTPUT = 0x100, BATTLE = 0x200, ACTING = 0x300, ACTOR = 0x400,
    ABILITY = 0x500, INPUT = 0x600, ANCHOR_X = 4, ANCHOR_Y = 7,
};

static uint32_t flags = 1, preview_flags = 1, mode = 1;
static uint32_t cursor_x, cursor_y, automatic_unit;
static int stock_result, stock_calls, restores;

void *window_host(khdays_ref address, size_t size)
{
    assert(address == BATTLE + 0xc930 && size == sizeof(flags));
    return &flags;
}

uint32_t MapCursor_GetMode(void)
{
    return mode;
}

int Battle_UsesAutomaticUnitCommandInput(uint32_t unit)
{
    assert(unit == INPUT);
    return automatic_unit != 0;
}

void MapCursor_SetTilePosition(uint32_t x, uint32_t y)
{
    assert(stock_calls == 1);
    ++restores;
    cursor_x = x;
    cursor_y = y;
}

int khdays_impl_Battle_RunAbilityTargetConfirmation(khdays_ref output, khdays_ref battle, int unit,
                                                    khdays_ref actor, khdays_ref ability, uint32_t x,
                                                    uint32_t y, int hover, int direction,
                                                    uint32_t footprint, int input_unit)
{
    assert(output == OUTPUT && battle == BATTLE && unit == ACTING && actor == ACTOR && ability == ABILITY);
    assert(x == (0x100 | ANCHOR_X) && y == (0x200 | ANCHOR_Y) && input_unit == INPUT);
    assert(hover >= 0 && direction >= 0 && footprint <= 3);
    ++stock_calls;
    cursor_x = 4;
    cursor_y = 8;
    flags = preview_flags;
    return stock_result;
}

int (*khdays_route_Battle_RunAbilityTargetConfirmation)(khdays_ref, khdays_ref, int, khdays_ref, khdays_ref,
                                                      uint32_t, uint32_t, int, int, uint32_t, int) =
    khdays_impl_Battle_RunAbilityTargetConfirmation;

static void preview(int hover, int direction, uint32_t footprint, int restores_expected)
{
    stock_calls = restores = 0;
    assert(khdays_route_Battle_RunAbilityTargetConfirmation(OUTPUT, BATTLE, ACTING, ACTOR, ABILITY,
                                                             0x100 | ANCHOR_X, 0x200 | ANCHOR_Y, hover,
                                                             direction, footprint, INPUT) == stock_result);
    assert(stock_calls == 1 && restores == restores_expected);
    assert(cursor_x == 4 && cursor_y == (restores_expected ? ANCHOR_Y : 8));
}

int main(void)
{
    preview(1, 0, 0, 0);
    gameplay_install_restore_target_cursor();
    preview(1, 0, 0, 1);

    stock_result = 1;
    preview(1, 0, 0, 0);
    stock_result = 0;

    preview_flags = 0;
    preview(1, 0, 0, 0); /* Stock returned before restoring hover. */
    preview_flags = 1;
    preview(1, 0, 0, 0); /* Hover was already disabled at entry. */
    flags = 1;

    automatic_unit = 1;
    preview(1, 0, 0, 0);
    automatic_unit = 0;
    mode = 4;
    preview(1, 0, 0, 0);
    mode = 1;
    preview(0, 0, 0, 0);
    preview(1, 1, 0, 0);
    preview(1, 0, 2, 0);
    puts("restore target cursor: OK");
    return 0;
}
