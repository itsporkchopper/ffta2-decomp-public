#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum { BATTLE = 0x100, ACTING = 0x200, TARGET_ACTOR = 0x400,
       ALLY = 0x500, ENEMY = 0x600, OUTPUT = 0x800, BASIC_ATTACK = 0x31f };

static int stock_calls, lookups, stock_allows = 1;
static uint32_t held, expanded, unit_flags;
static int owned = 1, inventory_checks;
static int attack_tiles = 1, release_buttons;
static khdays_ref actor = TARGET_ACTOR, target = ALLY;

int khdays_impl_Battle_TestAbilityTargetArea(khdays_ref battle, int acting, uint32_t weapon, uint32_t ability,
                                            uint32_t source_x, uint32_t source_y, uint32_t target_x,
                                            uint32_t target_y, int tiles, int confirmation, int adjacent,
                                            khdays_ref empty_out)
{
    assert(battle == BATTLE && acting == ACTING && weapon == 0x16 && ability);
    assert(source_x == 3 && source_y == 5 && target_x == 7 && target_y == 9);
    assert(tiles >= 0 && confirmation >= 0 && adjacent >= 0 && empty_out == OUTPUT);
    ++stock_calls;
    if (release_buttons)
        held = 0;
    return stock_allows;
}

int (*khdays_route_Battle_TestAbilityTargetArea)(khdays_ref, int, uint32_t, uint32_t,
                                               uint32_t, uint32_t, uint32_t, uint32_t, int, int, int,
                                               khdays_ref) = khdays_impl_Battle_TestAbilityTargetArea;

uint32_t Pad_GetHeld(void)
{
    return held;
}

uint32_t Unit_GetProperty(khdays_ref unit, int property)
{
    assert(unit == ACTING && property == 8);
    return unit_flags;
}

uint32_t Ability_GetInventoryItemId(int ability)
{
    if (ability >= 1 && ability <= 0x13)
        return 0x19b + ability;
    if (ability >= 0x14 && ability <= 0x26)
        return 0x188 + ability;
    if (ability >= 0xfb && ability <= 0x10d)
        return 0xa1 + ability;
    return 0;
}

int Inventory_GetOwnedCount(uint32_t item)
{
    assert(item == 0x19f || item == 0x1a0 || (item >= 0x1ab && item <= 0x1ae));
    ++inventory_checks;
    return owned;
}

int Battle_HasWeaponAttackAreaExpansion(int unit, int ability, int weapon)
{
    assert(unit == ACTING && ability == BASIC_ATTACK && weapon == 0x16);
    return expanded;
}

int Battle_BuildAbilityTileList(khdays_ref output, int unit, uint32_t weapon, uint32_t ability, uint32_t flags,
                               uint32_t source_x, int source_y, int target_x, int target_y)
{
    assert(!output && stock_calls == 1 && unit == ACTING && weapon == 0x16 && ability == BASIC_ATTACK);
    assert(flags == 1 && source_x == 3 && source_y == 5 && target_x == 7 && target_y == 9);
    return attack_tiles;
}

khdays_ref UnitActorManager_FindActorCoveringTile(khdays_ref manager, uint32_t x, uint32_t y)
{
    assert(manager == BATTLE + 0x9db8 && x == 7 && y == 9);
    assert(stock_calls == 1);
    ++lookups;
    return actor;
}

uint32_t UnitActor_GetUnit(khdays_ref existing_actor)
{
    assert(existing_actor == actor);
    return target;
}

int Unit_AreOnOpposingSides(int acting, int other)
{
    assert(acting == ACTING && (other == ALLY || other == ENEMY));
    return other == ENEMY;
}

static void expect_check(uint32_t ability, int tiles, int confirmation, int adjacent, int result, int lookups_expected)
{
    stock_calls = lookups = 0;
    assert(khdays_route_Battle_TestAbilityTargetArea(BATTLE, ACTING, 0x16, ability, 3, 5, 7, 9,
                                                   tiles, confirmation, adjacent, OUTPUT) == result);
    assert(stock_calls == 1 && lookups == lookups_expected);
}

int main(void)
{
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 0);
    expect_check(5, 1, 1, 0, 1, 0);
    gameplay_install_guard_friendly_basic_attacks();
    expect_check(BASIC_ATTACK, 0, 0, 0, 0, 1);

    target = ENEMY;
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 1);
    target = ACTING;
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 1);
    target = 0;
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 1);
    actor = 0;
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 1);
    actor = TARGET_ACTOR;
    target = ALLY;

    attack_tiles = 2;
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 1);
    attack_tiles = 1;

    release_buttons = 1;
    held = 4;
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 0);
    assert(!held);
    release_buttons = 0;
    expanded = 1;
    expect_check(BASIC_ATTACK, 0, 0, 0, 1, 0);
    expanded = 0;
    expect_check(BASIC_ATTACK, 1, 0, 0, 1, 0);
    expect_check(BASIC_ATTACK, 0, 1, 0, 1, 0);
    expect_check(BASIC_ATTACK, 0, 0, 1, 1, 0);
    expect_check(0x320, 0, 0, 0, 1, 0);

    stock_allows = 0;
    expect_check(BASIC_ATTACK, 0, 0, 0, 0, 0);
    puts("friendly attack guard: OK");

    stock_allows = 1;
    expect_check(5, 1, 1, 0, 1, 0);
    gameplay_install_protect_last_rare_consumable();
    expect_check(5, 0, 0, 0, 1, 0);
    assert(!inventory_checks);
    expect_check(5, 1, 1, 0, 0, 0);
    assert(inventory_checks == 1);
    for (uint32_t ability = 0x10; ability <= 0x13; ++ability)
        expect_check(ability, 1, 1, 0, 0, 0);
    expect_check(4, 1, 1, 0, 0, 0);
    expect_check(1, 1, 1, 0, 1, 0);
    expect_check(0x14, 1, 1, 0, 1, 0);
    expect_check(0x18, 1, 1, 0, 0, 0);
    expect_check(0xff, 1, 1, 0, 0, 0);
    expect_check(0x2a, 1, 1, 0, 1, 0);
    assert(inventory_checks == 8);

    owned = 2;
    expect_check(5, 1, 1, 0, 1, 0);
    owned = 1;
    held = 4;
    expect_check(5, 1, 1, 0, 1, 0);
    held = 0;
    const uint32_t exempt_flags[] = {1, 4, 0x10, 0x20};
    for (unsigned i = 0; i < sizeof(exempt_flags) / sizeof(*exempt_flags); ++i) {
        unit_flags = exempt_flags[i];
        expect_check(5, 1, 1, 0, 1, 0);
    }
    unit_flags = 0;
    expect_check(5, 1, 1, 1, 1, 0);
    assert(inventory_checks == 9);
    expect_check(BASIC_ATTACK, 0, 0, 0, 0, 1);
    puts("last rare consumable protection: OK");
    return 0;
}
