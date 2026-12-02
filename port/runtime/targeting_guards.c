#include "gameplay_qol.h"
#include "rare_consumables.h"

#include <stdint.h>

#include "window.h"

typedef int BattleTargetCheck(khdays_ref, int, uint32_t, uint32_t, uint32_t, uint32_t,
                              uint32_t, uint32_t, int, int, int, khdays_ref);

extern BattleTargetCheck *khdays_route_Battle_TestAbilityTargetArea;
extern BattleTargetCheck khdays_impl_Battle_TestAbilityTargetArea;
extern uint32_t Pad_GetHeld(void);
extern int Battle_HasWeaponAttackAreaExpansion(int unit, int ability, int weapon);
extern int Battle_BuildAbilityTileList(khdays_ref output, int unit, uint32_t weapon, uint32_t ability, uint32_t flags,
                                      uint32_t source_x, int source_y, int target_x, int target_y);
extern khdays_ref UnitActorManager_FindActorCoveringTile(khdays_ref manager, uint32_t x, uint32_t y);
extern uint32_t UnitActor_GetUnit(khdays_ref actor);
extern int Unit_AreOnOpposingSides(int first, int second);
extern uint32_t Unit_GetProperty(khdays_ref unit, int property);
extern uint32_t Ability_GetInventoryItemId(int ability);
extern int Inventory_GetOwnedCount(uint32_t item);

enum {
    BASIC_ATTACK = 0x31f, SELECT_BUTTON = 0x04,
    ACTOR_MANAGER = 0x9db8, EFFECT_TILES = 1, UNIT_FLAGS = 8, ITEM_CHARGE_EXEMPT = 0x35,
    GUARD_FRIENDLY_ATTACK = 1, RESERVE_RARE_CONSUMABLE = 2,
};

static unsigned targeting_guards;

static int is_friendly_single_tile_attack(khdays_ref battle, int unit, uint16_t weapon,
                                          uint8_t source_x, uint8_t source_y, uint8_t target_x, uint8_t target_y)
{
    if (Battle_HasWeaponAttackAreaExpansion(unit, BASIC_ATTACK, weapon))
        return 0;
    khdays_ref actor = UnitActorManager_FindActorCoveringTile(battle + ACTOR_MANAGER, target_x, target_y);
    if (!actor)
        return 0;

    int target = UnitActor_GetUnit(actor);
    /* Use the actual effect footprint to allow line attacks with several targets. */
    return target && target != unit && !Unit_AreOnOpposingSides(unit, target) &&
           Battle_BuildAbilityTileList(0, unit, weapon, BASIC_ATTACK, EFFECT_TILES,
                                       source_x, source_y, (int8_t)target_x, (int8_t)target_y) == 1;
}

static int would_use_last_rare_consumable(int unit, uint16_t ability)
{
    uint32_t item = Ability_GetInventoryItemId(ability);
    if (!is_shop_excluded_consumable(item))
        return 0;
    return !(Unit_GetProperty(unit, UNIT_FLAGS) & ITEM_CHARGE_EXEMPT) && Inventory_GetOwnedCount(item) == 1;
}

static int check_targeting_guards(khdays_ref battle, int unit, uint32_t weapon, uint32_t ability,
                                  uint32_t source_x, uint32_t source_y, uint32_t target_x,
                                  uint32_t target_y, int tile_flags, int confirmation, int adjacent,
                                  khdays_ref empty_out)
{
    uint32_t held_buttons = Pad_GetHeld();
    int allowed = khdays_impl_Battle_TestAbilityTargetArea(battle, unit, weapon, ability, source_x, source_y,
                                                          target_x, target_y, tile_flags, confirmation,
                                                          adjacent, empty_out);
    if (!allowed || (held_buttons & SELECT_BUTTON))
        return allowed;

    uint16_t selected_ability = ability;
    /* The initial cursor selection passes all three modes clear.
     * Its caller accepts queued automatic targets regardless of this return. */
    if ((targeting_guards & GUARD_FRIENDLY_ATTACK) && selected_ability == BASIC_ATTACK &&
        !tile_flags && !confirmation && !adjacent &&
        is_friendly_single_tile_attack(battle, unit, weapon, source_x, source_y, target_x, target_y))
        return 0;

    /* Only the final manual confirmation can reject a valid item preview. */
    if ((targeting_guards & RESERVE_RARE_CONSUMABLE) &&
        tile_flags == EFFECT_TILES && confirmation == 1 && !adjacent &&
        would_use_last_rare_consumable(unit, selected_ability))
        return 0;

    return allowed;
}

void gameplay_install_guard_friendly_basic_attacks(void)
{
    targeting_guards |= GUARD_FRIENDLY_ATTACK;
    khdays_route_Battle_TestAbilityTargetArea = check_targeting_guards;
}

void gameplay_install_protect_last_rare_consumable(void)
{
    targeting_guards |= RESERVE_RARE_CONSUMABLE;
    khdays_route_Battle_TestAbilityTargetArea = check_targeting_guards;
}
