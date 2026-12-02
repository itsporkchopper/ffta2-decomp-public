#include "save_data.h"
extern u8 *SaveData_GetFlagArray(void);
void SaveData_SetByteVariable(u32 variableIndex, u8 value)
{
    if (variableIndex > 0x257) variableIndex = 0x257;
    ((SaveMainBlock *)(SaveData_GetFlagArray() - SAVE_MAIN_BLOCK_OFFSET(flags)))->byteVariables[variableIndex] = value;
}
