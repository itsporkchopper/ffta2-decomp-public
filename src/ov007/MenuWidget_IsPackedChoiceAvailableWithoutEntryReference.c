#include "types.h"

typedef struct MenuWidgetPackedChoiceAvailabilityRecord { u8 choiceEnabled : 1; u8 pad; u16 pad2; u16 referencedEntryId; } MenuWidgetPackedChoiceAvailabilityRecord;
extern BOOL MenuWidget_BuildPackedChoiceAvailabilityRecord(u32 choiceType, MenuWidgetPackedChoiceAvailabilityRecord *availabilityRecord);

BOOL MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(u32 choiceType)
{
    MenuWidgetPackedChoiceAvailabilityRecord availabilityRecord;
    if (MenuWidget_BuildPackedChoiceAvailabilityRecord(choiceType, &availabilityRecord) == 0) {
        return 0;
    }
    if (availabilityRecord.choiceEnabled == 0) {
        return 0;
    }
    return availabilityRecord.referencedEntryId == 0xffff;
}
