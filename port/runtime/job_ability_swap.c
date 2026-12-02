#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_Unit_ChangeType)(khdays_ref unit, uint32_t job);
extern void khdays_impl_Unit_ChangeType(khdays_ref unit, uint32_t job);
extern uint32_t Unit_GetProperty(khdays_ref unit, int property);
extern int Unit_HasFixedLoadoutAbilityGroup(khdays_ref unit);
extern khdays_ref AbilityGroup_GetData(int group);
extern int BitArray_Test(khdays_ref data, uint32_t bit);
extern int Unit_SummarizeAbilityGroupLearning(int unit, int group, khdays_ref totals);

enum {
    RACE = 5, PRIMARY_GROUP = 0x0a, SECONDARY_GROUP = 0x0b, SECONDARY_OFFSET = 0x0f,
    GROUP_LIMIT = 0x60, FIXED_GROUP = 0x56, EXCLUDED_GROUP = 0x58, RACE_MASK = 4, RACE_BITS = 64,
};

static int selectable_secondary_group(khdays_ref unit, uint32_t group)
{
    if (!group || group >= GROUP_LIMIT || group == EXCLUDED_GROUP ||
        (group == FIXED_GROUP && Unit_HasFixedLoadoutAbilityGroup(unit)))
        return 0;

    khdays_ref data = AbilityGroup_GetData(group);
    if (!data)
        return 0;
    khdays_ref mask = data + RACE_MASK;
    uint32_t race = Unit_GetProperty(unit, RACE);
    /* The party picker admits universal groups and race-compatible learned groups. */
    return BitArray_Test(mask, 0) ||
           (race < RACE_BITS && BitArray_Test(mask, race) && Unit_SummarizeAbilityGroupLearning(unit, group, 0) > 0);
}

static void change_job_swapping_ability_sets(khdays_ref unit, uint32_t job)
{
    uint32_t old_primary = Unit_GetProperty(unit, PRIMARY_GROUP);
    uint32_t old_secondary = Unit_GetProperty(unit, SECONDARY_GROUP);
    khdays_impl_Unit_ChangeType(unit, job);
    if (old_secondary && old_primary != old_secondary && Unit_GetProperty(unit, PRIMARY_GROUP) == old_secondary &&
        !Unit_GetProperty(unit, SECONDARY_GROUP) && selectable_secondary_group(unit, old_primary))
        *(uint8_t *)window_host(unit + SECONDARY_OFFSET, 1) = old_primary;
}

void gameplay_install_swap_job_ability_sets(void)
{
    khdays_route_Unit_ChangeType = change_job_swapping_ability_sets;
}
