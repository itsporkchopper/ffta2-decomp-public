#include "entry_data.h"
#include "save_data.h"

extern void MI_CpuFill8(void *, s32, s32);
extern void MenuWidget_DecodeEntryResultValues(MenuEntryDefinition *, void *, s32);
extern s32 MenuWidget_HasEntryResultValues(void *);

#pragma opt_lifetimes off
#pragma opt_propagation off
void SaveData_PackSceneEntryParameters(SaveSceneEntryParameters *sceneEntryParameters, MenuEntryDefinition *entryDefinition)
{
    u8 entryResultValues[0x20];
    u16 i;
    u8 groupMemberCount;
    MenuEntryDefinition *saveOperationsEntry;
    u16 t;

    groupMemberCount = 0;
    if (sceneEntryParameters == 0 || entryDefinition == 0) {
        return;
    }
    i = sceneEntryParameters->entryResultBonusSelector;
    MI_CpuFill8(sceneEntryParameters, 0, 0x24);
    sceneEntryParameters->entryResultBonusSelector = i;
    if (entryDefinition->groupId == 0) {
        saveOperationsEntry = entryDefinition;
    } else {
        if (entryDefinition->unk_62 != 0) {
            sceneEntryParameters->entryFlags |= 8;
        }
        i = 0;
        goto c1;
b1:
        saveOperationsEntry = SystemData_GetMenuEntryDefinition(i);
        if (saveOperationsEntry->groupId == entryDefinition->groupId) {
            sceneEntryParameters->entryIds[groupMemberCount] = i;
            groupMemberCount++;
            if (groupMemberCount > 8) {
                goto e1;
            }
        }
        i++;
c1:
        if (i < 0x200) goto b1;
e1:
        i = 0;
        goto c2;
b2:
        if (SystemData_GetMenuEntryDefinition(sceneEntryParameters->entryIds[i])->entryKind != 5) {
            if (i != 0) {
                t = sceneEntryParameters->entryIds[0];
                sceneEntryParameters->entryIds[0] = sceneEntryParameters->entryIds[i];
                sceneEntryParameters->entryIds[i] = t;
            }
            goto e2;
        }
        i++;
c2:
        if (i < 8) goto b2;
e2:
        saveOperationsEntry = SystemData_GetMenuEntryDefinition(sceneEntryParameters->entryIds[0]);
    }
    sceneEntryParameters->saveOperations[0].a = saveOperationsEntry->saveOperations[0].a;
    sceneEntryParameters->saveOperations[0].b = saveOperationsEntry->saveOperations[0].b;
    sceneEntryParameters->saveOperations[0].c = saveOperationsEntry->saveOperations[0].c;
    sceneEntryParameters->saveOperations[0].d = saveOperationsEntry->saveOperations[0].d;
    sceneEntryParameters->saveOperations[1].a = saveOperationsEntry->saveOperations[1].a;
    sceneEntryParameters->saveOperations[1].b = saveOperationsEntry->saveOperations[1].b;
    sceneEntryParameters->saveOperations[1].c = saveOperationsEntry->saveOperations[1].c;
    sceneEntryParameters->saveOperations[1].d = saveOperationsEntry->saveOperations[1].d;
    sceneEntryParameters->saveOperations[2].a = saveOperationsEntry->saveOperations[2].a;
    sceneEntryParameters->saveOperations[2].b = saveOperationsEntry->saveOperations[2].b;
    sceneEntryParameters->saveOperations[2].c = saveOperationsEntry->saveOperations[2].c;
    sceneEntryParameters->saveOperations[2].d = saveOperationsEntry->saveOperations[2].d;
    sceneEntryParameters->saveOperations[3].a = saveOperationsEntry->saveOperations[3].a;
    sceneEntryParameters->saveOperations[3].b = saveOperationsEntry->saveOperations[3].b;
    sceneEntryParameters->saveOperations[3].c = saveOperationsEntry->saveOperations[3].c;
    sceneEntryParameters->saveOperations[3].d = saveOperationsEntry->saveOperations[3].d;
    sceneEntryParameters->baseGrowthGain = entryDefinition->baseGrowthGain;
    MenuWidget_DecodeEntryResultValues(saveOperationsEntry, entryResultValues, 1);
    if (MenuWidget_HasEntryResultValues(entryResultValues) == 0) {
        sceneEntryParameters->entryFlags |= 1;
    }
    switch (entryDefinition->entryKind) {
    case 3:
        sceneEntryParameters->entryFlags |= 2;
        break;
    case 4:
        sceneEntryParameters->entryFlags |= 4;
        break;
    }
}
