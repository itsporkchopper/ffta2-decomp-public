#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum { UNIT = 0x100, GROUP = 0x200, JOB = 3 };
static uint8_t primary, secondary, race = 1, mask = 2, stock_replacement;
static uint8_t old_primary, old_secondary;
static int mastered = 1, fixed_group, stock_calls;

uint32_t Unit_GetProperty(khdays_ref unit, int property)
{
    assert(unit == UNIT);
    switch (property) {
    case 5: return race;
    case 0xa: return primary;
    case 0xb: return secondary;
    default: assert(0); return 0;
    }
}

int Unit_HasFixedLoadoutAbilityGroup(khdays_ref unit)
{
    assert(unit == UNIT);
    return fixed_group;
}

khdays_ref AbilityGroup_GetData(int group)
{
    assert(group == old_primary);
    return GROUP;
}

int BitArray_Test(khdays_ref data, uint32_t bit)
{
    assert(data == GROUP + 4 && (bit == 0 || bit == race));
    return bit < 8 && (mask & (1 << bit)) != 0;
}

int Unit_SummarizeAbilityGroupLearning(int unit, int group, khdays_ref totals)
{
    assert(unit == UNIT && group == old_primary && !totals);
    return mastered;
}

void *window_host(khdays_ref address, size_t size)
{
    assert(address == UNIT + 0x0f && size == 1);
    return &secondary;
}

void khdays_impl_Unit_ChangeType(khdays_ref unit, uint32_t job)
{
    assert(unit == UNIT && job == JOB);
    assert(primary == old_primary && secondary == old_secondary);
    ++stock_calls;
    primary = JOB;
    if (secondary == primary)
        secondary = stock_replacement;
}

void (*khdays_route_Unit_ChangeType)(khdays_ref, uint32_t) = khdays_impl_Unit_ChangeType;

static void change(uint8_t before_primary, uint8_t before_secondary, uint8_t expected)
{
    stock_calls = 0;
    primary = old_primary = before_primary;
    secondary = old_secondary = before_secondary;
    khdays_route_Unit_ChangeType(UNIT, JOB);
    assert(stock_calls == 1 && primary == JOB && secondary == expected);
}

int main(void)
{
    change(1, 3, 0);
    gameplay_install_swap_job_ability_sets();
    change(1, 3, 1);
    change(1, 4, 4);
    change(1, 0, 0);
    change(0, 3, 0);
    change(3, 3, 0);
    change(0x58, 3, 0);

    fixed_group = 1;
    change(0x56, 3, 0);
    fixed_group = 0;

    mastered = 0;
    change(1, 3, 0);
    mask = 1;
    change(1, 3, 1);
    mask = 4;
    mastered = 1;
    change(1, 3, 0);
    mask = 2;

    stock_replacement = 7;
    change(1, 3, 7);
    puts("swap job ability sets: OK");
    return 0;
}
