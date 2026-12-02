#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "battle_cursor_input.h"
#include "context.h"
#include "gameplay_qol.h"
#include "window.h"

enum {
    BATTLE = 100, SOURCE = 1, FIRST = 2, SECOND = 3, ALLY = 4, INELIGIBLE = 5,
    MULTITILE = 6, ACTOR_MANAGER = BATTLE + 0x9db8, SELECTION = 20, RANGE = 24,
    ATTACK = 0x31f, SELECT = 4,
};

static uint32_t selection = ATTACK;
static uint8_t range[] = {3, 7, 4, 8, 4, 9, 4, 6, 6, 6};
static uint8_t tiles[][2] = {{0, 0}, {4, 7}, {3, 7}, {4, 6}, {4, 8}, {4, 9}, {7, 6}};
static uint8_t cursor_x, cursor_y;
static void *references[8];
static unsigned next_reference;
static uint32_t current_battle = BATTLE, active_unit = SOURCE, held = SELECT, cursor_mode = 1;
static int automatic, expanded, hidden, fainted, hidden_actor, transparent, no_map, blocked_footprint;
static int moves, large_hidden;
static char input_context, other_context;
static Context *owner = (Context *)&input_context;
static void (*tile_input)(int, int);
static void (*check_cursor)(void);

void *window_host(khdays_ref ref, size_t size)
{
    if (ref >= 1000)
        return references[ref - 1000];
    if (ref == RANGE) {
        assert(size == sizeof(range));
        return range;
    }
    assert(ref == SELECTION && size == sizeof(selection));
    return &selection;
}

khdays_ref khdays_reference(const void *ptr)
{
    unsigned index = next_reference++ % 8;
    references[index] = (void *)ptr;
    return 1000 + index;
}

Context *context_current(void) { return owner; }
uint32_t Battle_GetContext(void) { return current_battle; }
uint32_t Battle_GetContextUnit(void) { return active_unit; }
uint32_t MapCursor_GetMode(void) { return cursor_mode; }
uint32_t Pad_GetHeld(void) { return held; }
int Battle_UsesAutomaticUnitCommandInput(uint32_t unit) { assert(unit == SOURCE); return automatic; }
uint32_t Unit_GetNthWeapon(uint32_t unit, uint32_t index) { assert(unit == SOURCE && !index); return 0x19; }

int Battle_HasWeaponAttackAreaExpansion(int unit, int ability, int weapon)
{
    assert(unit == SOURCE && ability == ATTACK && weapon == 0x19);
    return expanded;
}

int Battle_BuildAbilityTileList(khdays_ref result, int unit, uint32_t weapon, uint32_t ability,
                                uint32_t flags, uint32_t sx, int sy, int tx, int ty)
{
    assert(!result && unit == SOURCE && weapon == 0x19 && ability == ATTACK && flags == 1);
    assert(sx == 4 && sy == 7);
    assert((tx == 3 && ty == 7) || (tx == 4 && ty == 6) || (tx == 6 && ty == 6));
    return blocked_footprint ? 2 : 1;
}

void UnitActor_GetTilePosition(khdays_ref actor, khdays_ref x, khdays_ref y)
{
    assert(actor == SOURCE);
    *(uint8_t *)window_host(x, 1) = tiles[actor][0];
    *(uint8_t *)window_host(y, 1) = tiles[actor][1];
}

int Unit_GetBattleSlotProperty(khdays_ref unit, uint32_t property)
{
    assert(unit > 0 && unit <= MULTITILE && (property == 0x2e || property == 0x2f));
    return tiles[unit][property - 0x2e];
}

int Unit_AreOnOpposingSides(khdays_ref source, khdays_ref target)
{
    assert(source == SOURCE);
    return target != ALLY && target != SOURCE;
}

int Unit_PassesObserverHiddenStateFilter(khdays_ref source, khdays_ref target)
{
    assert(source == SOURCE);
    return hidden != (int)target;
}

int Unit_TestKoStatus(int unit) { return fainted == unit; }
int UnitActor_IsVisibleByUnit(khdays_ref unit)
{
    return hidden_actor != (int)unit && !(large_hidden && unit == MULTITILE);
}
uint32_t UnitActor_GetAlphaByUnit(khdays_ref unit) { return transparent == (int)unit ? 0 : 31; }
khdays_ref UnitActor_GetUnit(khdays_ref actor) { assert(actor); return actor; }

khdays_ref UnitActorManager_FindActorCoveringTile(khdays_ref manager, uint32_t x, uint32_t y)
{
    assert(manager == ACTOR_MANAGER);
    for (khdays_ref unit = SOURCE; unit <= MULTITILE; ++unit)
        if (tiles[unit][0] == x && tiles[unit][1] == y)
            return unit;
    return x == 6 && (y == 5 || y == 6) ? MULTITILE : 0;
}

int Map_GetCursorTile(khdays_ref x, khdays_ref y)
{
    *(uint8_t *)window_host(x, 1) = cursor_x;
    *(uint8_t *)window_host(y, 1) = cursor_y;
    return !no_map;
}

void MapCursor_SetTilePosition(uint32_t x, uint32_t y)
{
    cursor_x = x;
    cursor_y = y;
    ++moves;
}

void gameplay_install_tile_input_listener(void (*listener)(int, int)) { tile_input = listener; }

int32_t khdays_impl_Battle_GetAbilityTargetResultClass(khdays_ref battle, uint32_t ability,
                                                      khdays_ref source, khdays_ref target)
{
    (void)battle;
    (void)ability;
    (void)source;
    return target == INELIGIBLE ? 0 : (target == FIRST ? 2 : 1);
}

int32_t (*khdays_route_Battle_GetAbilityTargetResultClass)(khdays_ref, uint32_t, khdays_ref, khdays_ref) =
    khdays_impl_Battle_GetAbilityTargetResultClass;

void khdays_impl_Battle_DimInvalidAbilityTargetActors(khdays_ref pairs, int count, int ability,
                                                      int unit, khdays_ref battle)
{
    assert(pairs == RANGE && count == 5 && unit == SOURCE && battle == BATTLE);
    cursor_mode = 4;
    Context *prior = owner;
    owner = (Context *)&other_context;
    assert(khdays_route_Battle_GetAbilityTargetResultClass(battle, ability, unit, SECOND) == 1);
    owner = prior;
    assert(khdays_route_Battle_GetAbilityTargetResultClass(battle, ability + 1, unit, SECOND) == 1);
    khdays_route_Battle_GetAbilityTargetResultClass(battle, ability, unit, FIRST);
    khdays_route_Battle_GetAbilityTargetResultClass(battle, ability, unit, ALLY);
    khdays_route_Battle_GetAbilityTargetResultClass(battle, ability, unit, INELIGIBLE);
    khdays_route_Battle_GetAbilityTargetResultClass(battle, ability, unit, SECOND);
    khdays_route_Battle_GetAbilityTargetResultClass(battle, ability, unit, MULTITILE);
    khdays_route_Battle_GetAbilityTargetResultClass(battle, ability, unit, FIRST);
    cursor_mode = 1;
}

void (*khdays_route_Battle_DimInvalidAbilityTargetActors)(khdays_ref, int, int, int, khdays_ref) =
    khdays_impl_Battle_DimInvalidAbilityTargetActors;

uint32_t khdays_impl_Battle_RunAbilityTargetTileSelection(uint32_t out, khdays_ref battle, uint32_t unit,
                                                          khdays_ref actor, khdays_ref sel, uint32_t config,
                                                          uint32_t input_unit)
{
    assert(out == 900 && battle == BATTLE && unit == SOURCE && actor == SOURCE &&
           sel == SELECTION && config == 23 && input_unit == SOURCE);
    khdays_route_Battle_DimInvalidAbilityTargetActors(RANGE, 5, selection, unit, battle);
    if (check_cursor)
        check_cursor();
    return 42;
}

uint32_t (*khdays_route_Battle_RunAbilityTargetTileSelection)(uint32_t, khdays_ref, uint32_t, khdays_ref,
                                                             khdays_ref, uint32_t, uint32_t) =
    khdays_impl_Battle_RunAbilityTargetTileSelection;

static void expect_move(int x, int y, int total)
{
    held = SELECT;
    tile_input(SELECT, SELECT);
    held = 0;
    tile_input(0, 0);
    assert(cursor_x == x && cursor_y == y && moves == total);
}

static void cycle_targets(void)
{
    /* From an in-range ally, jump to the first enemy, then cycle and wrap. */
    expect_move(3, 7, 1);
    expect_move(4, 6, 2);
    expect_move(6, 6, 3);
    cursor_y = 5; /* Another tile covered by the same enemy. */
    expect_move(3, 7, 4);
    large_hidden = 1;

    held = SELECT;
    tile_input(SELECT, SELECT);
    assert(cursor_x == 3 && cursor_y == 7 && moves == 4);
    held = SELECT | 1;
    tile_input(1, 1);
    tile_input(SELECT | 1, SELECT | 1);
    held = 0;
    tile_input(0, 0);
    held = SELECT;
    tile_input(SELECT, 2);
    held = 0;
    tile_input(0, 0);
    assert(moves == 4);

    hidden = SECOND;
    expect_move(3, 7, 4);
    hidden = 0;
    hidden_actor = SECOND;
    expect_move(3, 7, 4);
    hidden_actor = 0;
    fainted = SECOND;
    expect_move(3, 7, 4);
    fainted = 0;
    transparent = SECOND;
    expect_move(3, 7, 4);
    transparent = 0;
    blocked_footprint = 1;
    expect_move(3, 7, 4);
    blocked_footprint = 0;
    no_map = 1;
    expect_move(3, 7, 4);
    no_map = 0;

    cursor_mode = 4;
    expect_move(3, 7, 4);
    cursor_mode = 1;
    current_battle = 0;
    expect_move(3, 7, 4);
    current_battle = BATTLE;
    owner = (Context *)&other_context;
    expect_move(3, 7, 4);
    owner = (Context *)&input_context;
    expect_move(4, 6, 5);
}

static void no_cycle(void) { expect_move(4, 6, 5); }

static void run_picker(void)
{
    assert(khdays_route_Battle_RunAbilityTargetTileSelection(900, BATTLE, SOURCE, SOURCE, SELECTION, 23, SOURCE) == 42);
}

int main(void)
{
    /* The stock entry points begin linked straight through their original implementations. */
    cursor_x = 4;
    cursor_y = 8;
    run_picker();
    assert(!tile_input && !moves);
    gameplay_install_cycle_attack_targets();
    check_cursor = cycle_targets;
    run_picker();
    no_cycle();
    check_cursor = no_cycle;
    automatic = 1;
    run_picker();
    automatic = 0;
    expanded = 1;
    run_picker();
    expanded = 0;
    selection = 0x100;
    run_picker();
    selection = ATTACK;
    active_unit = 0;
    run_picker();
    puts("Cycle Attack targets: OK");
    return 0;
}
