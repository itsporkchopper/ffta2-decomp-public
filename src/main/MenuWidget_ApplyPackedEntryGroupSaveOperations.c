#include "types.h"
typedef struct { u32 flagIndex : 12; u32 variableIndex : 10; u32 variableOperation : 2; u32 operand : 8; } PackedEntrySaveOperation;
typedef struct { u8 p[0x10]; PackedEntrySaveOperation saveOperations[4]; } PackedEntryGroupSaveOperations;
extern void SaveData_ApplyFlagAndByteVariableOperation(u16 flagIndex, u32 flagValue, u16 variableIndex, u8 variableOperation, u8 operand);
void MenuWidget_ApplyPackedEntryGroupSaveOperations(PackedEntryGroupSaveOperations *packedOperations, s32 useFirstOperationPair)
{
    if (useFirstOperationPair != 0) {
        SaveData_ApplyFlagAndByteVariableOperation(packedOperations->saveOperations[0].flagIndex, 1, packedOperations->saveOperations[0].variableIndex, packedOperations->saveOperations[0].variableOperation, packedOperations->saveOperations[0].operand);
        SaveData_ApplyFlagAndByteVariableOperation(packedOperations->saveOperations[1].flagIndex, 1, packedOperations->saveOperations[1].variableIndex, packedOperations->saveOperations[1].variableOperation, packedOperations->saveOperations[1].operand);
    } else {
        SaveData_ApplyFlagAndByteVariableOperation(packedOperations->saveOperations[2].flagIndex, 1, packedOperations->saveOperations[2].variableIndex, packedOperations->saveOperations[2].variableOperation, packedOperations->saveOperations[2].operand);
        SaveData_ApplyFlagAndByteVariableOperation(packedOperations->saveOperations[3].flagIndex, 0, packedOperations->saveOperations[3].variableIndex, packedOperations->saveOperations[3].variableOperation, packedOperations->saveOperations[3].operand);
    }
}
