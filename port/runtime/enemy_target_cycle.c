#include "gameplay_qol.h"
#include "battle_cursor_input.h"

#include <stdint.h>

#include "context.h"
#include "window.h"

typedef uint32_t TilePicker(uint32_t, khdays_ref, uint32_t, khdays_ref, khdays_ref, uint32_t, uint32_t);
typedef void DimTargets(khdays_ref, int, int, int, khdays_ref);
typedef int32_t ClassifyTarget(khdays_ref, uint32_t, khdays_ref, khdays_ref);

extern TilePicker khdays_impl_Battle_RunAbilityTargetTileSelection;
extern TilePicker *khdays_route_Battle_RunAbilityTargetTileSelection;
extern DimTargets khdays_impl_Battle_DimInvalidAbilityTargetActors;
extern DimTargets *khdays_route_Battle_DimInvalidAbilityTargetActors;
extern ClassifyTarget khdays_impl_Battle_GetAbilityTargetResultClass;
extern ClassifyTarget *khdays_route_Battle_GetAbilityTargetResultClass;

extern khdays_ref Battle_GetContext(void);
extern khdays_ref Battle_GetContextUnit(void);
extern int Battle_UsesAutomaticUnitCommandInput(uint32_t unit);
extern uint32_t Unit_GetNthWeapon(uint32_t unit, uint32_t index);
extern int Battle_HasWeaponAttackAreaExpansion(int unit, int ability, int weapon);
extern int Battle_BuildAbilityTileList(khdays_ref output, int unit, uint32_t weapon, uint32_t ability,
                                      uint32_t flags, uint32_t source_x, int source_y, int target_x, int target_y);
extern void UnitActor_GetTilePosition(khdays_ref actor, khdays_ref x, khdays_ref y);
extern int Unit_GetBattleSlotProperty(khdays_ref unit, uint32_t property);
extern int Unit_AreOnOpposingSides(khdays_ref source, khdays_ref target);
extern int Unit_PassesObserverHiddenStateFilter(khdays_ref source, khdays_ref target);
extern int Unit_TestKoStatus(int unit);
extern int UnitActor_IsVisibleByUnit(khdays_ref unit);
extern uint32_t UnitActor_GetAlphaByUnit(khdays_ref unit);
extern khdays_ref UnitActorManager_FindActorCoveringTile(khdays_ref manager, uint32_t x, uint32_t y);
extern khdays_ref UnitActor_GetUnit(khdays_ref actor);
extern uint32_t MapCursor_GetMode(void);
extern int Map_GetCursorTile(khdays_ref x, khdays_ref y);
extern void MapCursor_SetTilePosition(uint32_t x, uint32_t y);
extern uint32_t Pad_GetHeld(void);

enum {
    BASIC_ATTACK = 0x31f, SELECT_BUTTON = 4, FREE_TILE_CURSOR = 1, ACTOR_MANAGER = 0x9db8,
    TILE_X = 0x2e, TILE_Y = 0x2f, EFFECT_TILES = 1, BATTLE_SLOT_COUNT = 18,
};

typedef struct { uint8_t x, y; } Tile;
typedef struct { khdays_ref unit; Tile tile; } Target;

typedef struct {
    Context *owner;
    khdays_ref battle, unit, actor;
    uint32_t weapon;
    const Tile *range;
    int range_count, target_count, select_pending;
    Target targets[BATTLE_SLOT_COUNT];
} AttackPicker;

static AttackPicker picker;

static int picker_is_current(void)
{
    return picker.owner && picker.owner == context_current() && picker.battle == Battle_GetContext() &&
           picker.unit == Battle_GetContextUnit();
}

static int same_tile(Tile a, Tile b)
{
    return a.x == b.x && a.y == b.y;
}

static uint32_t run_attack_picker(uint32_t out, khdays_ref battle, uint32_t unit, khdays_ref actor,
                                  khdays_ref selection, uint32_t config, uint32_t input_unit)
{
    if (picker.owner || !battle || !unit || !actor || !selection || unit != input_unit ||
        battle != Battle_GetContext() || unit != Battle_GetContextUnit() ||
        (uint16_t)*(const uint32_t *)window_host(selection, sizeof(uint32_t)) != BASIC_ATTACK ||
        Battle_UsesAutomaticUnitCommandInput(input_unit))
        return khdays_impl_Battle_RunAbilityTargetTileSelection(out, battle, unit, actor, selection, config, input_unit);

    uint32_t weapon = Unit_GetNthWeapon(unit, 0);
    if (Battle_HasWeaponAttackAreaExpansion(unit, BASIC_ATTACK, weapon))
        return khdays_impl_Battle_RunAbilityTargetTileSelection(out, battle, unit, actor, selection, config, input_unit);

    picker = (AttackPicker){.owner = context_current(), .battle = battle, .unit = unit, .actor = actor, .weapon = weapon};
    uint32_t result = khdays_impl_Battle_RunAbilityTargetTileSelection(out, battle, unit, actor, selection, config, input_unit);
    picker = (AttackPicker){0};
    return result;
}

static void collect_range_targets(khdays_ref pairs, int count, int ability, int unit, khdays_ref battle)
{
    if (ability != BASIC_ATTACK || battle != picker.battle || (khdays_ref)unit != picker.unit ||
        !pairs || count <= 0 || !picker_is_current() || MapCursor_GetMode() != FREE_TILE_CURSOR) {
        khdays_impl_Battle_DimInvalidAbilityTargetActors(pairs, count, ability, unit, battle);
        return;
    }

    /* The stock highlighting pass checks actors on each tile in its range.
     * Consume those results while the original tile list is still live. */
    picker.target_count = 0;
    picker.select_pending = 0;
    picker.range = window_host(pairs, (size_t)count * sizeof(Tile));
    picker.range_count = count;
    khdays_impl_Battle_DimInvalidAbilityTargetActors(pairs, count, ability, unit, battle);
    picker.range = NULL;
}

static int target_covers_tile(khdays_ref unit, Tile tile)
{
    khdays_ref actor = UnitActorManager_FindActorCoveringTile(picker.battle + ACTOR_MANAGER, tile.x, tile.y);
    return actor && UnitActor_GetUnit(actor) == unit;
}

static int32_t collect_target_class(khdays_ref battle, uint32_t ability, khdays_ref source, khdays_ref target)
{
    int32_t result = khdays_impl_Battle_GetAbilityTargetResultClass(battle, ability, source, target);
    if (!result || !target || !picker.range || picker.target_count == BATTLE_SLOT_COUNT ||
        ability != BASIC_ATTACK || battle != picker.battle || source != picker.unit || !picker_is_current() ||
        !Unit_AreOnOpposingSides(source, target))
        return result;

    for (int i = 0; i < picker.target_count; ++i)
        if (picker.targets[i].unit == target)
            return result;

    Tile anchor = {Unit_GetBattleSlotProperty(target, TILE_X), Unit_GetBattleSlotProperty(target, TILE_Y)};
    for (int i = 0; i < picker.range_count; ++i) {
        if (same_tile(picker.range[i], anchor) && target_covers_tile(target, anchor)) {
            picker.targets[picker.target_count++] = (Target){target, anchor};
            return result;
        }
    }
    /* Large actors can cover a legal tile while their anchor is out of range. */
    for (int i = 0; i < picker.range_count; ++i) {
        Tile tile = picker.range[i];
        if (target_covers_tile(target, tile)) {
            picker.targets[picker.target_count++] = (Target){target, tile};
            break;
        }
    }
    return result;
}

static int target_still_selectable(Target target, Tile source)
{
    return target_covers_tile(target.unit, target.tile) && !Unit_TestKoStatus(target.unit) &&
           Unit_AreOnOpposingSides(picker.unit, target.unit) &&
           Unit_PassesObserverHiddenStateFilter(picker.unit, target.unit) &&
           UnitActor_IsVisibleByUnit(target.unit) && UnitActor_GetAlphaByUnit(target.unit) &&
           Battle_BuildAbilityTileList(0, picker.unit, picker.weapon, BASIC_ATTACK, EFFECT_TILES,
                                       source.x, source.y, (int8_t)target.tile.x, (int8_t)target.tile.y) == 1;
}

static void cycle_attack_target(int pressed, int buttons)
{
    if ((pressed != SELECT_BUTTON && !picker.select_pending) || !picker.target_count ||
        !picker_is_current() || MapCursor_GetMode() != FREE_TILE_CURSOR)
        return;

    /* A clean tap cycles on release so holding Select can still override
     * the friendly Attack guard with A on the currently aimed tile. */
    uint32_t held = Pad_GetHeld();
    if (pressed == SELECT_BUTTON && buttons == SELECT_BUTTON && held == SELECT_BUTTON) {
        picker.select_pending = 1;
        return;
    }
    if (!picker.select_pending || (held == SELECT_BUTTON && !pressed && !buttons))
        return;
    picker.select_pending = 0;
    if (held || pressed || buttons)
        return;

    Tile current;
    if (!Map_GetCursorTile(khdays_reference(&current.x), khdays_reference(&current.y)))
        return;
    Tile source;
    UnitActor_GetTilePosition(picker.actor, khdays_reference(&source.x), khdays_reference(&source.y));

    khdays_ref current_actor = UnitActorManager_FindActorCoveringTile(picker.battle + ACTOR_MANAGER, current.x, current.y);
    khdays_ref current_unit = current_actor ? UnitActor_GetUnit(current_actor) : 0;
    int next = 0;
    for (int i = 0; i < picker.target_count; ++i)
        if (picker.targets[i].unit == current_unit) {
            next = i + 1;
            break;
        }

    for (int i = 0; i < picker.target_count; ++i) {
        Target target = picker.targets[(next + i) % picker.target_count];
        if (target.unit != current_unit && target_still_selectable(target, source)) {
            MapCursor_SetTilePosition(target.tile.x, target.tile.y);
            return;
        }
    }
}

void gameplay_install_cycle_attack_targets(void)
{
    khdays_route_Battle_RunAbilityTargetTileSelection = run_attack_picker;
    khdays_route_Battle_DimInvalidAbilityTargetActors = collect_range_targets;
    khdays_route_Battle_GetAbilityTargetResultClass = collect_target_class;
    gameplay_install_tile_input_listener(cycle_attack_target);
}
