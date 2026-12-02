#include "types.h"

typedef struct {
    u8 presetByAmountKindAndItemCount[2][3];
    u8 reserved[2];
} MenuWidgetTimedEntryRequirementPresets;

const MenuWidgetTimedEntryRequirementPresets gMenuWidgetTimedEntryRequirementMessagePresetStorage = {
    { { 4, 5, 6 }, { 7, 8, 9 } },
    { 0, 0 },
};
