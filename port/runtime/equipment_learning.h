#ifndef PORT_EQUIPMENT_LEARNING_H
#define PORT_EQUIPMENT_LEARNING_H

#include <stdint.h>

#include "window.h"

enum { LAST_LEARNING_EQUIPMENT = 0x19b, LEARNING_ROWS_PER_ITEM = 3, UNIT_ABILITY_PROGRESS_BYTES = 0xc8, ABILITY_MASTERY_BIT = 0x80 };

/* ItemAbility_BuildLearningRows writes these 12-byte DS records. */
typedef struct {
    khdays_ref progress;
    uint16_t ability;
    uint8_t stock_eligible, hidden, has_progress, job_label, limit, earned;
} LearningRow;

_Static_assert(sizeof(LearningRow) == 12 && offsetof(LearningRow, stock_eligible) == 6 &&
               offsetof(LearningRow, limit) == 10 && offsetof(LearningRow, earned) == 11,
               "DS ability learning row layout");

uint32_t ItemAbility_BuildLearningRows(khdays_ref unit, uint32_t item, uint32_t capacity, khdays_ref rows);

static inline int equipment_teaches_started_ability(khdays_ref unit, uint32_t item)
{
    if (!item || item > LAST_LEARNING_EQUIPMENT)
        return 0;

    LearningRow rows[LEARNING_ROWS_PER_ITEM];
    uint32_t count = ItemAbility_BuildLearningRows(unit, item, LEARNING_ROWS_PER_ITEM, khdays_reference(rows));
    for (uint32_t i = 0; i < count; ++i) {
        const LearningRow *row = &rows[i];
        if (row->stock_eligible && row->has_progress && row->limit && row->earned &&
            !(row->earned & ABILITY_MASTERY_BIT))
            return 1;
    }
    return 0;
}

#endif
