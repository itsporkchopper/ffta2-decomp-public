#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    CONTEXT = 0x100, ENTRY = 0x200, UNIT = 0x300, ABILITIES = UNIT + 0x4e,
    QUERY = 0x400, REACTION = 0x341, SUPPORT = 0x36a,
};
static khdays_ref selected_entry = ENTRY, selected_unit = UNIT;
static uint16_t abilities[2], optimized_abilities[2];
static int stock_calls, reaction_available, support_available, invalid_with_support;

void *window_host(khdays_ref address, size_t size)
{
    if (address == CONTEXT + 0x6c && size == sizeof(selected_entry))
        return &selected_entry;
    if (address == ENTRY && size == sizeof(selected_unit))
        return &selected_unit;
    assert((address == ABILITIES || address == ABILITIES + 2) && size == sizeof(uint16_t));
    return &abilities[(address - ABILITIES) / 2];
}

khdays_ref khdays_reference(const void *host)
{
    assert(*(const uint32_t *)host == 0x100);
    return QUERY;
}

uint32_t Unit_GetProperty(khdays_ref unit, int property)
{
    assert(property == 0x26);
    return unit == UNIT ? ABILITIES : 0;
}

void khdays_impl_PartyMenu_ApplyBuiltEquipmentSet(khdays_ref context)
{
    assert(context == CONTEXT);
    ++stock_calls;
    if (selected_unit) {
        abilities[0] = optimized_abilities[0];
        abilities[1] = optimized_abilities[1];
    }
}

void (*khdays_route_PartyMenu_ApplyBuiltEquipmentSet)(khdays_ref) = khdays_impl_PartyMenu_ApplyBuiltEquipmentSet;

int Unit_TestAbilityLearningFilter(khdays_ref unit, int ability, int entry,
                                   khdays_ref query, khdays_ref not_learned)
{
    assert(stock_calls == 1 && unit == UNIT && entry == 0 && query == QUERY && !not_learned);
    assert(ability == REACTION || ability == SUPPORT);
    return ability == REACTION ? reaction_available : support_available;
}

uint32_t Unit_PreviewEquipmentAbilityChange(khdays_ref unit, int ability)
{
    assert(unit == UNIT && ability == SUPPORT && !abilities[1] && support_available);
    return invalid_with_support ? 0x80000004u : 0;
}

static void optimize(void)
{
    stock_calls = 0;
    abilities[0] = REACTION;
    abilities[1] = SUPPORT;
    khdays_route_PartyMenu_ApplyBuiltEquipmentSet(CONTEXT);
    assert(stock_calls == 1);
}

int main(void)
{
    reaction_available = support_available = 1;
    optimize();
    assert(!abilities[0] && !abilities[1]);

    gameplay_install_preserve_optimize_abilities();
    optimize();
    assert(abilities[0] == REACTION && abilities[1] == SUPPORT);

    reaction_available = 0;
    invalid_with_support = 1;
    optimize();
    assert(!abilities[0] && !abilities[1]);

    support_available = 0;
    invalid_with_support = 0;
    optimize();
    assert(!abilities[1]);

    optimized_abilities[0] = 0x342;
    optimized_abilities[1] = 0x36b;
    optimize();
    assert(abilities[0] == 0x342 && abilities[1] == 0x36b);

    selected_unit = 0;
    optimize();
    assert(abilities[0] == REACTION && abilities[1] == SUPPORT);
    puts("Optimize abilities: OK");
    return 0;
}
