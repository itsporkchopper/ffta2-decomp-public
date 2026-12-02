#include "types.h"
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
extern void SaveData_SetByteVariable(u32 variableIndex, u32 value);
extern u32 SaveData_GetByteVariable(u32 variableIndex);
void SaveData_ApplyFlagAndByteVariableOperation(u32 a, u32 b, u32 variableIndex, u32 variableOperation, u8 operand)
{
    s32 v;
    if (a != 0) SaveData_SetFlag(a, b);
    if (variableIndex == 0) return;
    switch (variableOperation) {
    case 0:
        SaveData_SetByteVariable(variableIndex, operand);
        break;
    case 1:
        v = SaveData_GetByteVariable(variableIndex);
        v = v + operand;
        if (v > 0xff) v = 0xff;
        SaveData_SetByteVariable(variableIndex, (u8)v);
        break;
    case 2:
        v = SaveData_GetByteVariable(variableIndex) - operand;
        if (v < 0) v = 0;
        SaveData_SetByteVariable(variableIndex, (u8)v);
        break;
    }
}
