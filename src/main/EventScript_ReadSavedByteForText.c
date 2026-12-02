#include "types.h"
extern s32 SaveData_GetByteVariable(s32 variableIndex);
extern void Text_SetPrimaryArgument(u32 primaryArgument);
s32 EventScript_ReadSavedByteForText(s32 variableIndex)
{
    s32 savedByteValue = SaveData_GetByteVariable(variableIndex);
    Text_SetPrimaryArgument(savedByteValue);
    return savedByteValue;
}
