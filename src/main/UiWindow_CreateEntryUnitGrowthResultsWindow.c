#include "types.h"
extern void *UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void UiWindow_HandleEntryUnitGrowthResultsMessage(void);
void *UiWindow_CreateEntryUnitGrowthResultsWindow(u16 entryId, u16 optionalEntryResourceKey, u8 resultCode, u8 baseGrowthGain, u32 clearsEntryUnitAssignments, u32 layoutDataAddress)
{
    struct { u16 entryId; u16 optionalEntryResourceKey; u8 resultCode; u8 baseGrowthGain; u16 pad; u32 clearsEntryUnitAssignments : 1; u32 pad8 : 31; u32 layoutDataAddress; u32 f10; void *initialization; u32 f18; } initRecord;
    initRecord.entryId = entryId;
    initRecord.optionalEntryResourceKey = optionalEntryResourceKey;
    initRecord.resultCode = resultCode;
    initRecord.baseGrowthGain = baseGrowthGain;
    initRecord.clearsEntryUnitAssignments = clearsEntryUnitAssignments;
    initRecord.layoutDataAddress = layoutDataAddress;
    initRecord.initialization = &initRecord;
    return UiObj_Create(0, 0xb4, UiWindow_HandleEntryUnitGrowthResultsMessage, &initRecord.f10);
}
