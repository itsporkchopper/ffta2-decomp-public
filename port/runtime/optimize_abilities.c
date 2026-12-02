#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_PartyMenu_ApplyBuiltEquipmentSet)(khdays_ref);
extern void khdays_impl_PartyMenu_ApplyBuiltEquipmentSet(khdays_ref context);
extern uint32_t Unit_GetProperty(khdays_ref unit, int property);
extern int Unit_TestAbilityLearningFilter(khdays_ref unit, int ability, int entry,
                                          khdays_ref query, khdays_ref not_learned);
extern uint32_t Unit_PreviewEquipmentAbilityChange(khdays_ref unit, int ability);

enum {
    SELECTED_ENTRY = 0x6c, EQUIPPED_ABILITY_ADDRESS = 0x26,
    LEARNING_QUERY_EQUIPPED_ONLY = 1u << 8,
};

static void optimize_preserving_abilities(khdays_ref context)
{
    khdays_ref entry = *(const khdays_ref *)window_host(context + SELECTED_ENTRY, sizeof(entry));
    khdays_ref unit = *(const khdays_ref *)window_host(entry, sizeof(unit));
    khdays_ref abilities = Unit_GetProperty(unit, EQUIPPED_ABILITY_ADDRESS);
    if (!abilities) {
        khdays_impl_PartyMenu_ApplyBuiltEquipmentSet(context);
        return;
    }

    /* The reaction and support selections are consecutive u16 fields in the DS unit. */
    uint16_t *reaction = window_host(abilities, sizeof(*reaction));
    uint16_t *support = window_host(abilities + sizeof(*reaction), sizeof(*support));
    uint16_t old_reaction = *reaction;
    uint16_t old_support = *support;
    khdays_impl_PartyMenu_ApplyBuiltEquipmentSet(context);

    /* Optimize clears all slots before installing the final gear. Check the
     * stock equipment ability filter against that final loadout. */
    uint32_t equipped_only = LEARNING_QUERY_EQUIPPED_ONLY;
    khdays_ref query = khdays_reference(&equipped_only);
    if (old_reaction && !*reaction && Unit_TestAbilityLearningFilter(unit, old_reaction, 0, query, 0))
        *reaction = old_reaction;
    if (old_support && !*support && Unit_TestAbilityLearningFilter(unit, old_support, 0, query, 0) &&
        !Unit_PreviewEquipmentAbilityChange(unit, old_support))
        *support = old_support;
}

void gameplay_install_preserve_optimize_abilities(void)
{
    khdays_route_PartyMenu_ApplyBuiltEquipmentSet = optimize_preserving_abilities;
}
