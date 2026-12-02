#include "equipment_learning.h"
#include "gameplay_qol.h"

extern uint32_t (*khdays_route_Unit_EvaluateEquipmentLearningProgress)(khdays_ref, int, int);
extern uint32_t khdays_impl_Unit_EvaluateEquipmentLearningProgress(khdays_ref unit, int increment, int test_only);
extern uint32_t Unit_GetProperty(khdays_ref unit, int property);
extern int ItemAbility_EvaluateProgressIncrement(khdays_ref row, uint32_t increment, int test_only);

enum {
    EQUIPMENT_SLOTS = 5,
    STOCK_AWARD = UINT8_MAX, LEARNED_FLAG = 0x2000,
};

static uint32_t collect_equipment_rows(khdays_ref unit, khdays_ref equipment, khdays_ref rows)
{
    const uint16_t *items = window_host(equipment, EQUIPMENT_SLOTS * sizeof(*items));
    uint32_t count = 0;
    for (unsigned i = 0; i < EQUIPMENT_SLOTS; ++i) {
        if (items[i])
            count += ItemAbility_BuildLearningRows(unit, items[i], LEARNING_ROWS_PER_ITEM,
                                                  rows + count * sizeof(LearningRow));
    }
    return count;
}

static uint32_t continue_training(khdays_ref unit, int increment, int test_only)
{
    uint32_t completed = khdays_impl_Unit_EvaluateEquipmentLearningProgress(unit, increment, test_only);
    if (increment <= 0 || (test_only && completed) || !Unit_GetProperty(unit, 6))
        return completed;

    khdays_ref equipment = Unit_GetProperty(unit, 0x25);
    khdays_ref equipped_support = Unit_GetProperty(unit, 0x26);
    if (!equipment || !equipped_support)
        return completed;
    khdays_ref progress_base = equipped_support + 4;

    LearningRow rows[EQUIPMENT_SLOTS * LEARNING_ROWS_PER_ITEM];
    khdays_ref rows_ref = khdays_reference(rows);
    uint32_t count = collect_equipment_rows(unit, equipment, rows_ref);
    uint8_t chosen[UNIT_ABILITY_PROGRESS_BYTES] = {0};
    for (unsigned i = 0; i < count; ++i) {
        const LearningRow *row = &rows[i];
        unsigned index = row->progress - progress_base;
        if (index >= UNIT_ABILITY_PROGRESS_BYTES)
            continue;
        if (row->stock_eligible) {
            chosen[index] = STOCK_AWARD;
        } else if (row->has_progress && row->limit && row->earned && !(row->earned & ABILITY_MASTERY_BIT)) {
            uint8_t previous = chosen[index];
            /* A progress byte may appear on multiple pieces of equipment.
             * Credit it once and honor the highest applicable mastery threshold. */
            if (previous != STOCK_AWARD && (!previous || row->limit > rows[previous - 1].limit))
                chosen[index] = i + 1;
        }
    }

    uint32_t newly_completed = 0;
    for (unsigned i = 0; i < UNIT_ABILITY_PROGRESS_BYTES; ++i) {
        if (!chosen[i] || chosen[i] == STOCK_AWARD)
            continue;
        khdays_ref row = rows_ref + (chosen[i] - 1) * sizeof(LearningRow);
        newly_completed |= ItemAbility_EvaluateProgressIncrement(row, increment, test_only);
        if (test_only && newly_completed)
            return completed | newly_completed;
    }
    if (newly_completed) {
        /* Unit_EvaluateEquipmentLearningProgress sets this on a committed mastery. */
        uint16_t *flags = window_host(unit + 0x0a, sizeof(*flags));
        *flags |= LEARNED_FLAG;
    }
    return completed | newly_completed;
}

void gameplay_install_continue_ap_training(void)
{
    khdays_route_Unit_EvaluateEquipmentLearningProgress = continue_training;
}
