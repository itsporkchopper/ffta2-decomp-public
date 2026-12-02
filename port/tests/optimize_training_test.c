#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "equipment_learning.h"
#include "gameplay_qol.h"

enum { UNIT = 0x100, SET = 0x200, OTHER_SET = 0x300, ROWS = 0x400, TRAINING = 0x16, STRONGER = 0x18 };
static uint16_t equipment[5];
static LearningRow *learning_rows;
static unsigned stock_calls, row_calls;
static uint32_t held;
static int owned = 1, compatible = 1, teaches = 1, has_progress = 1;
static uint8_t earned = 7;

typedef uint32_t RankedCandidate(khdays_ref, khdays_ref, int, int, int);
typedef uint32_t EquipmentCheck(uint32_t, uint32_t, uint32_t, uint32_t, khdays_ref, uint32_t, int);

void *window_host(khdays_ref address, size_t size)
{
    assert(address == SET && size == sizeof(uint16_t));
    return equipment;
}

khdays_ref khdays_reference(const void *pointer)
{
    learning_rows = (void *)pointer;
    return ROWS;
}

uint32_t Pad_GetHeld(void)
{
    return held;
}

uint32_t ItemAbility_BuildLearningRows(khdays_ref unit, uint32_t item, uint32_t capacity, khdays_ref rows)
{
    assert(unit == UNIT && capacity == LEARNING_ROWS_PER_ITEM && rows == ROWS);
    ++row_calls;
    if (item == STRONGER)
        return 0;
    assert(item == TRAINING);
    learning_rows[0] = (LearningRow){.stock_eligible = teaches, .has_progress = has_progress,
                                    .limit = 50, .earned = earned};
    return 1;
}

uint32_t khdays_impl_Unit_CheckEquipmentForTemplateAndType(uint32_t template_id, uint32_t job, uint32_t permission,
                                                          uint32_t support, khdays_ref set, uint32_t mask, int slot)
{
    assert(!template_id && job == 16 && !permission && !support && !mask);
    if (set == OTHER_SET || slot == 1)
        return 0;
    assert(set == SET && slot == 0);
    return equipment[0] == TRAINING && !compatible;
}

EquipmentCheck *khdays_route_Unit_CheckEquipmentForTemplateAndType = khdays_impl_Unit_CheckEquipmentForTemplateAndType;

uint32_t khdays_impl_PartyMenu_SelectRankedEquipmentCandidate(khdays_ref unit, khdays_ref set,
                                                              int min_category, int max_category, int slot)
{
    assert(unit == UNIT && set == SET && min_category == 0 && max_category == 2 && !slot);
    assert(equipment[0] == 0x80); /* The slot is clean before either stock pass. */
    ++stock_calls;
    assert(!khdays_route_Unit_CheckEquipmentForTemplateAndType(0, 16, 0, 0, OTHER_SET, 0, 0));
    assert(!khdays_route_Unit_CheckEquipmentForTemplateAndType(0, 16, 0, 0, SET, 0, 1));
    uint32_t candidate = 0;
    if (owned) {
        equipment[0] = TRAINING;
        if (!khdays_route_Unit_CheckEquipmentForTemplateAndType(0, 16, 0, 0, set, 0, slot))
            candidate = TRAINING;
    }
    equipment[0] = STRONGER;
    if (!khdays_route_Unit_CheckEquipmentForTemplateAndType(0, 16, 0, 0, set, 0, slot))
        candidate = STRONGER;
    return candidate;
}

RankedCandidate *khdays_route_PartyMenu_SelectRankedEquipmentCandidate =
    khdays_impl_PartyMenu_SelectRankedEquipmentCandidate;

static void optimize(uint32_t expected_item, unsigned expected_passes, unsigned expected_row_calls)
{
    stock_calls = row_calls = 0;
    equipment[0] = 0x80;
    assert(khdays_route_PartyMenu_SelectRankedEquipmentCandidate(UNIT, SET, 0, 2, 0) == expected_item);
    assert(stock_calls == expected_passes && row_calls == expected_row_calls);
}

int main(void)
{
    optimize(STRONGER, 1, 0);
    gameplay_install_optimize_for_ability_training();
    optimize(TRAINING, 1, 2);
    held = 4;
    optimize(STRONGER, 1, 0);
    held = 0;

    earned = 0;
    optimize(STRONGER, 2, 2);
    earned = ABILITY_MASTERY_BIT | 50;
    optimize(STRONGER, 2, 2);
    earned = 7;
    teaches = 0;
    optimize(STRONGER, 2, 2);
    teaches = 1;
    has_progress = 0;
    optimize(STRONGER, 2, 2);
    has_progress = 1;

    compatible = 0;
    optimize(STRONGER, 2, 1);
    compatible = 1;
    owned = 0;
    optimize(STRONGER, 2, 1);
    owned = 1;

    equipment[0] = STRONGER;
    assert(!khdays_route_Unit_CheckEquipmentForTemplateAndType(0, 16, 0, 0, SET, 0, 0));
    assert(row_calls == 1);
    puts("Optimize for ability training: OK");
    return 0;
}
