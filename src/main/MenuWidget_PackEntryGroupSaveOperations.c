#include "entry_data.h"
#include "menu_widget_kinds.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct { u32 flagIndex : 12; u32 variableIndex : 10; u32 variableOperation : 2; u32 operand : 8; } PackedEntrySaveOperation;
typedef struct { u16 memberEntryIds[8]; PackedEntrySaveOperation saveOperations[4]; } PackedEntryGroupSaveOperations;
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summaryOut);
void MenuWidget_PackEntryGroupSaveOperations(u32 entryId, PackedEntryGroupSaveOperations *packedOperations)
{
    MenuWidgetEntryGroupSummary groupSummary;
    MenuEntryDefinition *entryDefinition;
    s32 entryCount, j, i;
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    MI_CpuFill8(packedOperations, 0, 0x24);
    entryCount = MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &groupSummary);
    packedOperations->memberEntryIds[0] = groupSummary.representativeEntryId;
    i = j = 1;
    goto c0;
b0:
    {
        u16 memberEntryId = groupSummary.entryIds[i];
        i++;
        if (groupSummary.representativeEntryId != memberEntryId) { packedOperations->memberEntryIds[j] = memberEntryId; j++; }
    }
c0:
    if (i < entryCount) goto b0;
    packedOperations->saveOperations[0].flagIndex = entryDefinition->saveOperations[0].a;
    packedOperations->saveOperations[0].variableIndex = entryDefinition->saveOperations[0].b;
    packedOperations->saveOperations[0].variableOperation = entryDefinition->saveOperations[0].c;
    packedOperations->saveOperations[0].operand = entryDefinition->saveOperations[0].d;
    packedOperations->saveOperations[1].flagIndex = entryDefinition->saveOperations[1].a;
    packedOperations->saveOperations[1].variableIndex = entryDefinition->saveOperations[1].b;
    packedOperations->saveOperations[1].variableOperation = entryDefinition->saveOperations[1].c;
    packedOperations->saveOperations[1].operand = entryDefinition->saveOperations[1].d;
    packedOperations->saveOperations[2].flagIndex = entryDefinition->saveOperations[2].a;
    packedOperations->saveOperations[2].variableIndex = entryDefinition->saveOperations[2].b;
    packedOperations->saveOperations[2].variableOperation = entryDefinition->saveOperations[2].c;
    packedOperations->saveOperations[2].operand = entryDefinition->saveOperations[2].d;
    packedOperations->saveOperations[3].flagIndex = entryDefinition->saveOperations[3].a;
    packedOperations->saveOperations[3].variableIndex = entryDefinition->saveOperations[3].b;
    packedOperations->saveOperations[3].variableOperation = entryDefinition->saveOperations[3].c;
    packedOperations->saveOperations[3].operand = entryDefinition->saveOperations[3].d;
}
