#include "types.h"

extern u8 gMenuWidgetChoiceAvailabilityTypeOrder[];
extern BOOL MenuWidget_BuildPackedChoiceAvailabilityRecord(u32 choiceType, u8 *availabilityRecord);

#pragma opt_strength_reduction off
void MenuWidget_BuildPackedChoiceAvailabilityList(u8 *choiceTable)
{
    u8 *choiceRecords = choiceTable + 2;
    u8 *choiceTypeOrder = gMenuWidgetChoiceAvailabilityTypeOrder;
    s32 i = 0;
    choiceTable[0] = 0;
    goto cond;
body:
    if (MenuWidget_BuildPackedChoiceAvailabilityRecord(choiceTypeOrder[i], choiceRecords + choiceTable[0] * 6)) {
        choiceTable[0]++;
    }
    i++;
cond:
    if (i < 5) goto body;
}
