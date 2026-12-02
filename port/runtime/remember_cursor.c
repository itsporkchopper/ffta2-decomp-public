#include "gameplay_qol.h"

#include <stdint.h>

#include "context.h"
#include "window.h"

typedef int MoveSelection(int manager, int unit, int c, int d, int camera,
                         int f, int g, khdays_ref task);

extern MoveSelection *khdays_route_Battle_RunUnitMovementSelection;
extern MoveSelection khdays_impl_Battle_RunUnitMovementSelection;
extern void (*khdays_route_Battle_SetUnitSelectionEnabled)(uint32_t enabled);
extern void khdays_impl_Battle_SetUnitSelectionEnabled(uint32_t enabled);
extern int (*khdays_route_ScriptBuiltin_RecordUnitTurnStart)(khdays_ref vm, uint32_t id);
extern int khdays_impl_ScriptBuiltin_RecordUnitTurnStart(khdays_ref vm, uint32_t id);
extern int (*khdays_route_BattleMenu_BuildRootChoiceEntries)(khdays_ref, khdays_ref, khdays_ref);
extern int khdays_impl_BattleMenu_BuildRootChoiceEntries(khdays_ref host, khdays_ref config, khdays_ref rows);
extern int BitArray_Test(khdays_ref bits, uint32_t index);
extern khdays_ref Battle_GetContext(void);
extern khdays_ref Battle_GetContextUnit(void);
extern int Battle_UsesAutomaticUnitCommandInput(khdays_ref unit);
extern khdays_ref UnitActor_FindByUnit(int manager, int unit);
extern int Unit_GetBattleSlotProperty(int unit, int property);
extern int Battle_IsTileSearchDestinationAllowed(khdays_ref search, int x, int y, uint32_t cost);
extern uint32_t MapCursor_GetMode(void);
extern void MapCursor_SetTilePosition(int x, int y);
extern int Map_GetCursorTile(khdays_ref x, khdays_ref y);

enum {
    TILE_X = 0x2e, TILE_Y = 0x2f, MOVE_BUDGET = 0x34, TILE_SEARCH = 0xc0, FREE_TILE_CURSOR = 1,
    ROOT_REMEMBERED_CHOICE = 0x02131130, ROW_IDS = 0x408, DISABLED_ROWS = 0x7c4, ACT_COMMAND = 3,
};

typedef struct {
    khdays_ref battle;
    int unit;
    uint8_t origin_x, origin_y;
} MoveOrigin;

static struct {
    MoveOrigin origin;
    uint8_t x, y;
} remembered_move;

static struct {
    Context *owner;
    MoveOrigin origin;
    int manager, opened;
} move_picker;

static int has_remembered_tile(MoveOrigin origin)
{
    MoveOrigin remembered = remembered_move.origin;
    return remembered.unit == origin.unit && remembered.battle == origin.battle &&
           remembered.origin_x == origin.origin_x && remembered.origin_y == origin.origin_y;
}

static void enable_selection_with_remembered_cursor(uint32_t enabled)
{
    khdays_impl_Battle_SetUnitSelectionEnabled(enabled);
    if (!enabled || move_picker.opened || move_picker.owner != context_current() ||
        !move_picker.origin.unit || MapCursor_GetMode() != FREE_TILE_CURSOR)
        return;

    move_picker.opened = 1;
    MoveOrigin origin = move_picker.origin;
    if (!has_remembered_tile(origin) || Battle_GetContext() != origin.battle ||
        Battle_GetContextUnit() != (khdays_ref)origin.unit)
        return;

    khdays_ref actor = UnitActor_FindByUnit(move_picker.manager, origin.unit);
    if (!actor)
        return;

    khdays_ref search = *(const khdays_ref *)window_host(actor + TILE_SEARCH, sizeof(search));
    int x = remembered_move.x, y = remembered_move.y;
    if (search && Battle_IsTileSearchDestinationAllowed(search, x, y,
                                                        (uint16_t)Unit_GetBattleSlotProperty(origin.unit, MOVE_BUDGET)))
        MapCursor_SetTilePosition(x, y);
}

static int select_move_with_cursor_memory(int manager, int unit, int c, int d, int camera,
                                          int f, int g, khdays_ref task)
{
    khdays_ref battle = Battle_GetContext();
    if (!battle || !unit || (khdays_ref)unit != Battle_GetContextUnit() ||
        Battle_UsesAutomaticUnitCommandInput(unit))
        return khdays_impl_Battle_RunUnitMovementSelection(manager, unit, c, d, camera, f, g, task);

    MoveOrigin origin = {
        battle, unit, Unit_GetBattleSlotProperty(unit, TILE_X), Unit_GetBattleSlotProperty(unit, TILE_Y),
    };
    Context *owner = context_current();
    move_picker.owner = owner;
    move_picker.origin = origin;
    move_picker.manager = manager;
    move_picker.opened = 0;
    int moved = khdays_impl_Battle_RunUnitMovementSelection(manager, unit, c, d, camera, f, g, task);
    if (move_picker.owner == owner && move_picker.origin.unit == unit) {
        int opened = move_picker.opened;
        move_picker.owner = NULL;
        move_picker.origin.unit = 0;
        if (opened) {
            remembered_move.origin.unit = 0;
            if (!moved) {
                uint8_t x = UINT8_MAX, y = UINT8_MAX;
                if (Map_GetCursorTile(khdays_reference(&x), khdays_reference(&y)) &&
                    x != UINT8_MAX && y != UINT8_MAX && (x != origin.origin_x || y != origin.origin_y)) {
                    remembered_move.origin = origin;
                    remembered_move.x = x;
                    remembered_move.y = y;
                }
            }
        }
    }
    return moved;
}

static int start_turn_clearing_cursor_memory(khdays_ref vm, uint32_t id)
{
    remembered_move.origin.unit = 0;
    return khdays_impl_ScriptBuiltin_RecordUnitTurnStart(vm, id);
}

static int build_root_choices_with_memory(khdays_ref host, khdays_ref config, khdays_ref rows)
{
    uint16_t *remembered = window_host(ROOT_REMEMBERED_CHOICE, sizeof(*remembered));
    uint16_t previous = *remembered;
    int count = khdays_impl_BattleMenu_BuildRootChoiceEntries(host, config, rows);
    if (previous == ACT_COMMAND && count >= 3 && count <= 4) {
        const uint16_t *ids = window_host(rows + ROW_IDS, count * sizeof(*ids));
        for (int i = 0; i < count; ++i) {
            if (ids[i] == ACT_COMMAND && !BitArray_Test(host + DISABLED_ROWS, i)) {
                *remembered = ACT_COMMAND;
                break;
            }
        }
    }
    return count;
}

void gameplay_install_remember_cursor(void)
{
    khdays_route_Battle_RunUnitMovementSelection = select_move_with_cursor_memory;
    khdays_route_Battle_SetUnitSelectionEnabled = enable_selection_with_remembered_cursor;
    khdays_route_ScriptBuiltin_RecordUnitTurnStart = start_turn_clearing_cursor_memory;
    khdays_route_BattleMenu_BuildRootChoiceEntries = build_root_choices_with_memory;
}
