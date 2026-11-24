#include "types.h"
typedef struct { u8 pad[4]; s16 drawPriority; s16 insertionIndex; } UiPriorityEntryAccess;

s32 UiObj_ComparePriorityEntries(UiPriorityEntryAccess *leftEntry, UiPriorityEntryAccess *rightEntry)
{
    s32 comparison = rightEntry->drawPriority - leftEntry->drawPriority;
    if (comparison == 0) { comparison = leftEntry->insertionIndex - rightEntry->insertionIndex; return comparison; }
    return comparison;
}
