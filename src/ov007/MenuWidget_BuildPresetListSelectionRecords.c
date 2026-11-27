#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct { u8 presetCode; u8 selectionOffset; u16 valueCount; u16 visibleColumnBaseIndex; u16 selectedValueIndex; u16 *values; } MenuWidgetPresetListSelectionRecord;
typedef struct { u8 recordCount; u8 selectedRecordIndex; u16 payloadStorageHalfwords[0x201]; MenuWidgetPresetListSelectionRecord selectionRecords[3]; } MenuWidgetPresetListSelectionWorkspace;

extern u32 MenuWidget_GetTextChoiceCount(u32 presetIndex);
extern u8 MenuWidget_GetListPresetCode(u32 presetIndex, u32 codeIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 MenuWidget_CollectFilteredTextContentIdsThunk(u32 filterMask, void *outputBuffer, u32 maxCount);
extern void MenuWidget_AssignEligibleTextContentOrderIfListGateClear(u32 textContentId);
extern u32 MenuWidget_CollectFilteredEntryIdsThunk(u32 filterFlags, void *outputBuffer, u32 maxCount);
extern void MenuWidget_StartEntryCountdownThunk(u32 entryId);
extern u32 MenuWidget_CollectFilteredMessageImageIdsThunk(u32 filterMask, void *outputBuffer, u32 maxCount);
extern void MenuWidget_AssignEligibleMessageImageOrder(u32 messageImageId);
extern u32 MenuWidget_GetMessageImageListBuiltFlag(void);
extern void MenuWidget_SetMessageImageListBuiltFlag(u32 builtFlag);
extern u8 gMenuWidgetResourceSource[];

void MenuWidget_BuildPresetListSelectionRecords(MenuWidgetPresetListSelectionWorkspace *workspace, u32 presetIndex)
{
    s32 recordIndex;
    u32 collectedValueCount;
    u32 payloadHalfwordOffset;
    u32 valueIndex;
    u16 *byteListStorage;
    u32 collectionLimit;
    u8 presetCode;
    u32 payloadHalfwordIndex;
    MenuWidgetPresetListSelectionRecord *selectionRecord;
    u32 recordByteOffset;
    u8 *recordsByteBase;
    if (presetIndex >= 6) {
        return;
    }
    workspace->recordCount = MenuWidget_GetTextChoiceCount(presetIndex);
    MI_CpuFill8(workspace->selectionRecords, 0, 0x24);
    payloadHalfwordOffset = 0;
    recordIndex = 0;
    goto cond;
body:
    recordByteOffset = recordIndex * 12;
    recordsByteBase = (u8 *)workspace->selectionRecords;
    selectionRecord = (MenuWidgetPresetListSelectionRecord *)(recordsByteBase + recordByteOffset);
    selectionRecord->presetCode = MenuWidget_GetListPresetCode(presetIndex, (u8)recordIndex);
    presetCode = selectionRecord->presetCode;
    collectionLimit = 0x200 - payloadHalfwordOffset;
    switch (presetCode) {
    case 0:
        if (gMenuWidgetResourceSource[0] == 0) {
            byteListStorage = &workspace->payloadStorageHalfwords[payloadHalfwordOffset];
            collectedValueCount = MenuWidget_CollectFilteredTextContentIdsThunk(3, byteListStorage, collectionLimit);
            valueIndex = 0;
            goto c0;
b0:
            MenuWidget_AssignEligibleTextContentOrderIfListGateClear(((u8 *)byteListStorage)[valueIndex]);
            valueIndex++;
c0:
            if (valueIndex < collectedValueCount) goto b0;
        } else {
            collectedValueCount = MenuWidget_CollectFilteredTextContentIdsThunk(4, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        }
        break;
    case 1:
        collectedValueCount = MenuWidget_CollectFilteredEntryIdsThunk(0x1000010, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        valueIndex = 0;
        goto c1;
b1:
        payloadHalfwordIndex = payloadHalfwordOffset + valueIndex;
        MenuWidget_StartEntryCountdownThunk(workspace->payloadStorageHalfwords[payloadHalfwordIndex]);
        valueIndex++;
c1:
        if (valueIndex < collectedValueCount) goto b1;
        break;
    case 2:
        collectedValueCount = MenuWidget_CollectFilteredEntryIdsThunk(0x1000020, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        valueIndex = 0;
        goto c2;
b2:
        payloadHalfwordIndex = payloadHalfwordOffset + valueIndex;
        MenuWidget_StartEntryCountdownThunk(workspace->payloadStorageHalfwords[payloadHalfwordIndex]);
        valueIndex++;
c2:
        if (valueIndex < collectedValueCount) goto b2;
        break;
    case 3:
        collectedValueCount = MenuWidget_CollectFilteredEntryIdsThunk(0x1020000, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        break;
    case 4:
        collectedValueCount = MenuWidget_CollectFilteredEntryIdsThunk(0x100, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        break;
    case 5:
        collectedValueCount = MenuWidget_CollectFilteredEntryIdsThunk(0x2000, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        break;
    case 6:
        collectedValueCount = MenuWidget_CollectFilteredEntryIdsThunk(0x40, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        valueIndex = 0;
        goto c6;
b6:
        payloadHalfwordIndex = payloadHalfwordOffset + valueIndex;
        MenuWidget_StartEntryCountdownThunk(workspace->payloadStorageHalfwords[payloadHalfwordIndex]);
        valueIndex++;
c6:
        if (valueIndex < collectedValueCount) goto b6;
        break;
    case 7:
        if (gMenuWidgetResourceSource[0] == 0) {
            byteListStorage = &workspace->payloadStorageHalfwords[payloadHalfwordOffset];
            collectedValueCount = MenuWidget_CollectFilteredMessageImageIdsThunk(3, byteListStorage, collectionLimit);
            valueIndex = 0;
            goto c7;
b7:
            MenuWidget_AssignEligibleMessageImageOrder(((u8 *)byteListStorage)[valueIndex]);
            valueIndex++;
c7:
            if (valueIndex < collectedValueCount) goto b7;
            if (MenuWidget_GetMessageImageListBuiltFlag() == 0) {
                MenuWidget_SetMessageImageListBuiltFlag(1);
            }
        } else {
            collectedValueCount = MenuWidget_CollectFilteredMessageImageIdsThunk(4, &workspace->payloadStorageHalfwords[payloadHalfwordOffset], collectionLimit);
        }
        break;
    }
    workspace->selectionRecords[recordIndex].valueCount = collectedValueCount;
    workspace->selectionRecords[recordIndex].visibleColumnBaseIndex = 0;
    workspace->selectionRecords[recordIndex].selectedValueIndex = 0;
    workspace->selectionRecords[recordIndex].values = &workspace->payloadStorageHalfwords[payloadHalfwordOffset];
    payloadHalfwordOffset += collectedValueCount;
    if (payloadHalfwordOffset >= 0x200) {
        return;
    }
    recordIndex++;
cond:
    if (recordIndex < workspace->recordCount) goto body;
}
