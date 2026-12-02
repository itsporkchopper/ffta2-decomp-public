#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "context.h"
#include "gameplay_qol.h"
#include "window.h"

enum {
    BATTLE = 0x100, MANAGER = 0x200, UNIT = 0x300, OTHER = 0x400, ACTOR = 0x500,
    TASK = 0x600, SEARCH = 0x700, HOST = 0x800, CONF = 0x900, ROWS = 0xa00,
    CURSOR_FREE = 1, TURN_STOCK_RESULT = 2, ROOT_MEMORY = 0x02131130,
};

struct Context { int tag; };
static Context player, worker, *current = &player;
static khdays_ref battle = BATTLE, current_unit = UNIT, search = SEARCH;
static uint32_t cursor_mode = CURSOR_FREE;
static int automatic, route_count, stock_moved, stock_x = 6, stock_y = 7, legal = 1;
static int cursor_x, cursor_y, before_input_x, before_input_y, origin_x = 4;
static int map_available = 1;
static int switch_context, stock_disabled_rows, root_choice_count = 3;
static uint16_t root_choice, root_choices[4] = {2, 3, 4};
static void *argument[2];
static unsigned nrefs;
Context *context_current(void) { return current; }
khdays_ref Battle_GetContext(void) { return battle; }
khdays_ref Battle_GetContextUnit(void) { return current_unit; }
int Battle_UsesAutomaticUnitCommandInput(khdays_ref unit) { return automatic; }
uint32_t MapCursor_GetMode(void) { return cursor_mode; }

void *window_host(khdays_ref address, size_t size)
{
    if (address == ACTOR + 0xc0 && size == sizeof(search))
        return &search;
    if (address == ROOT_MEMORY && size == sizeof(root_choice))
        return &root_choice;
    assert(address == ROWS + 0x408 && size == root_choice_count * sizeof(*root_choices));
    return root_choices;
}

khdays_ref khdays_reference(const void *host)
{
    assert(nrefs < 2);
    argument[nrefs++] = (void *)host;
    return nrefs;
}

int Map_GetCursorTile(khdays_ref x, khdays_ref y)
{
    assert(x && x <= 2 && y && y <= 2 && x != y);
    *(uint8_t *)argument[x - 1] = cursor_x;
    *(uint8_t *)argument[y - 1] = cursor_y;
    return map_available;
}

void MapCursor_SetTilePosition(int x, int y)
{
    cursor_x = x;
    cursor_y = y;
}

khdays_ref UnitActor_FindByUnit(int manager, int unit)
{
    assert(manager == MANAGER && unit == UNIT);
    return ACTOR;
}

int Unit_GetBattleSlotProperty(int unit, int property)
{
    assert(unit == UNIT);
    if (property == 0x2e)
        return origin_x;
    if (property == 0x2f)
        return 7;
    assert(property == 0x34);
    return 0x10004;
}

int Battle_IsTileSearchDestinationAllowed(khdays_ref request, int x, int y, uint32_t budget)
{
    assert(request == SEARCH && x == 6 && y == 7 && budget == 4);
    return legal;
}

void khdays_impl_Battle_SetUnitSelectionEnabled(uint32_t enabled) { ++route_count; }

void (*khdays_route_Battle_SetUnitSelectionEnabled)(uint32_t) = khdays_impl_Battle_SetUnitSelectionEnabled;

int khdays_impl_Battle_RunUnitMovementSelection(int manager, int unit, int c, int d, int camera,
                                                int f, int g, khdays_ref task)
{
    assert(manager == MANAGER && unit == UNIT && camera == 3 && task == TASK);
    MapCursor_SetTilePosition(origin_x, 7);
    if (switch_context)
        current = &worker;
    khdays_route_Battle_SetUnitSelectionEnabled(1);
    current = &player;
    before_input_x = cursor_x;
    before_input_y = cursor_y;
    if (stock_x >= 0)
        MapCursor_SetTilePosition(stock_x, stock_y);
    khdays_route_Battle_SetUnitSelectionEnabled(0);
    return stock_moved;
}

int (*khdays_route_Battle_RunUnitMovementSelection)(int, int, int, int, int, int, int, khdays_ref) =
    khdays_impl_Battle_RunUnitMovementSelection;

int khdays_impl_ScriptBuiltin_RecordUnitTurnStart(khdays_ref vm, uint32_t id)
{
    assert(vm == TASK && id != 0);
    return TURN_STOCK_RESULT;
}

int (*khdays_route_ScriptBuiltin_RecordUnitTurnStart)(khdays_ref, uint32_t) =
    khdays_impl_ScriptBuiltin_RecordUnitTurnStart;

int khdays_impl_BattleMenu_BuildRootChoiceEntries(khdays_ref host, khdays_ref config, khdays_ref rows)
{
    assert(host == HOST && config == CONF && rows == ROWS);
    root_choice = 2;
    return root_choice_count;
}

int (*khdays_route_BattleMenu_BuildRootChoiceEntries)(khdays_ref, khdays_ref, khdays_ref) =
    khdays_impl_BattleMenu_BuildRootChoiceEntries;

int BitArray_Test(khdays_ref bits, uint32_t index)
{
    assert(bits == HOST + 0x7c4 && index < 4);
    return (stock_disabled_rows >> index) & 1;
}

static void move(int expected_x)
{
    nrefs = 0;
    int before = route_count;
    assert(khdays_route_Battle_RunUnitMovementSelection(MANAGER, UNIT, 0, 0, 3, 0, 0, TASK) == stock_moved);
    assert(route_count == before + 2 && before_input_x == expected_x && before_input_y == 7);
}

static void render_menu(uint16_t previous, uint16_t expected)
{
    root_choice = previous;
    assert(khdays_route_BattleMenu_BuildRootChoiceEntries(HOST, CONF, ROWS) == root_choice_count);
    assert(root_choice == expected);
}

int main(void)
{
    move(4);
    render_menu(3, 2);
    gameplay_install_remember_cursor();
    move(4);
    move(6);

    stock_x = -1;
    switch_context = 1;
    move(4);
    switch_context = 0;
    move(6);
    search = 0;
    stock_x = 6;
    move(4);
    search = SEARCH;
    legal = 0;
    move(4);
    legal = 1;
    move(6);
    current_unit = OTHER;
    move(4);
    current_unit = UNIT;
    automatic = 1;
    move(4);
    automatic = 0;
    move(6);

    assert(khdays_route_ScriptBuiltin_RecordUnitTurnStart(TASK, 0x123) == TURN_STOCK_RESULT);
    map_available = 0;
    move(4);
    map_available = 1;
    move(4);
    origin_x = 3;
    move(3);
    stock_moved = 1;
    move(6);
    stock_moved = 0;
    move(3);

    render_menu(3, 3);
    stock_disabled_rows = 2;
    render_menu(3, 2);
    stock_disabled_rows = 0;
    render_menu(4, 2);
    render_menu(1, 2);
    root_choice_count = 4;
    root_choices[0] = 1;
    root_choices[1] = 2;
    root_choices[2] = 3;
    root_choices[3] = 4;
    render_menu(3, 3);
    puts("Remember battle cursor: OK");
    return 0;
}
