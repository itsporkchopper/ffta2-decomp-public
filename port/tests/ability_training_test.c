#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum { UNIT = 0x20, EQUIPMENT = UNIT + 0x44, PROGRESS = UNIT + 0x52, ROWS = 0x200 };

typedef struct {
    khdays_ref progress;
    uint16_t ability;
    uint8_t stock, hidden, present, job, limit, earned;
} LearningRow;

_Alignas(uint32_t) static uint8_t unit_memory[0x180];
static uint8_t *rows_memory;
static unsigned supplemental_checks;
static int compact_unit, empty_unit;

void *window_host(khdays_ref address, size_t size)
{
    if (address >= ROWS) {
        assert(rows_memory && address - ROWS + size <= 15 * sizeof(LearningRow));
        return rows_memory + address - ROWS;
    }
    assert(address + size <= sizeof(unit_memory));
    return unit_memory + address;
}

khdays_ref khdays_reference(const void *host)
{
    rows_memory = (uint8_t *)host;
    return ROWS;
}

uint32_t Unit_GetProperty(khdays_ref unit, int property)
{
    assert(unit == UNIT);
    if (property == 6)
        return empty_unit ? 0 : 0x0c;
    if (compact_unit)
        return 0;
    if (property == 0x25)
        return EQUIPMENT;
    assert(property == 0x26);
    return PROGRESS - 4;
}

static void row(LearningRow *out, khdays_ref progress, uint8_t limit, uint8_t stock)
{
    *out = (LearningRow){.progress = progress, .present = 1, .limit = limit, .stock = stock,
                         .earned = unit_memory[progress]};
}

uint32_t ItemAbility_BuildLearningRows(khdays_ref unit, uint32_t item, uint32_t capacity, khdays_ref result)
{
    assert(unit == UNIT && capacity == 3);
    LearningRow *rows = window_host(result, 3 * sizeof(*rows));
    switch (item) {
    case 1:
        row(&rows[0], PROGRESS, 12, 0);
        row(&rows[1], PROGRESS + 1, 20, 0);
        row(&rows[2], PROGRESS + 2, 20, 0);
        return 3;
    case 2:
        row(&rows[0], PROGRESS, 14, 0);
        row(&rows[1], PROGRESS + 1, 20, 1);
        row(&rows[2], 2, 20, 0); /* Fallback outside the unit's own progress. */
        return 3;
    case 3:
        row(&rows[0], PROGRESS + 3, 20, 0);
        row(&rows[1], PROGRESS + 4, 20, 0);
        return 2;
    default:
        assert(0);
        return 0;
    }
}

int ItemAbility_EvaluateProgressIncrement(khdays_ref address, uint32_t increment, int probe)
{
    const LearningRow *entry = window_host(address, sizeof(*entry));
    assert(entry->progress == PROGRESS || entry->progress == PROGRESS + 3);
    supplemental_checks++;
    unsigned value = entry->earned + increment;
    int completed = value >= entry->limit;
    if (!probe)
        unit_memory[entry->progress] = completed ? entry->limit | 0x80 : value;
    return completed;
}

uint32_t khdays_impl_Unit_EvaluateEquipmentLearningProgress(khdays_ref unit, int increment, int probe)
{
    assert(unit == UNIT);
    if (increment > 0 && !probe && !compact_unit && !empty_unit)
        unit_memory[PROGRESS + 1] += increment;
    return 0;
}

uint32_t (*khdays_route_Unit_EvaluateEquipmentLearningProgress)(khdays_ref, int, int) =
    khdays_impl_Unit_EvaluateEquipmentLearningProgress;

int main(void)
{
    const uint16_t equipment[] = {1, 2, 3, 0, 0};
    const uint8_t progress[] = {10, 5, 0, 17, 0x94};
    memcpy(unit_memory + EQUIPMENT, equipment, sizeof(equipment));
    memcpy(unit_memory + PROGRESS, progress, sizeof(progress));
    unit_memory[2] = 10;

    assert(khdays_route_Unit_EvaluateEquipmentLearningProgress(UNIT, 3, 1) == 0);
    gameplay_install_continue_ap_training();
    assert(khdays_route_Unit_EvaluateEquipmentLearningProgress(UNIT, 3, 1) == 1);
    assert(memcmp(unit_memory + PROGRESS, progress, sizeof(progress)) == 0);
    assert(unit_memory[UNIT + 0x0b] == 0);
    assert(khdays_route_Unit_EvaluateEquipmentLearningProgress(UNIT, 3, 0) == 1);
    assert(supplemental_checks == 4);
    assert(unit_memory[PROGRESS] == 13); /* One award and the higher mastery threshold. */
    assert(unit_memory[PROGRESS + 1] == 8); /* Stock award only. */
    assert(unit_memory[PROGRESS + 2] == 0);
    assert(unit_memory[PROGRESS + 3] == 0x94);
    assert(unit_memory[PROGRESS + 4] == 0x94);
    assert(unit_memory[2] == 10 && unit_memory[UNIT + 0x0b] == 0x20);

    assert(khdays_route_Unit_EvaluateEquipmentLearningProgress(UNIT, 0, 0) == 0);
    assert(khdays_route_Unit_EvaluateEquipmentLearningProgress(UNIT, -1, 0) == 0);
    compact_unit = 1;
    assert(khdays_route_Unit_EvaluateEquipmentLearningProgress(UNIT, 3, 0) == 0);
    compact_unit = 0;
    empty_unit = 1;
    assert(khdays_route_Unit_EvaluateEquipmentLearningProgress(UNIT, 3, 0) == 0);
    assert(supplemental_checks == 4);
    puts("AP training: OK");
    return 0;
}
