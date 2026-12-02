#include "types.h"

typedef struct {
    u8 durationTicks[3];
    u8 reserved;
} UiEntryResultCounterPhaseDurations;

const UiEntryResultCounterPhaseDurations gUiWindowEntryResultCounterPhaseDurationsStorage = {
    { 8, 16, 4 }, 0,
};
