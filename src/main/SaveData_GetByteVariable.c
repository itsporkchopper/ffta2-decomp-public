#include "save_data.h"
extern u8 *SaveData_GetFlagArray(void);
u8 SaveData_GetByteVariable(u32 variableIndex)
{
    if (variableIndex > 0x257) variableIndex = 0x257;
    return ((SaveMainBlock *)(SaveData_GetFlagArray() - SAVE_MAIN_BLOCK_OFFSET(flags)))->byteVariables[variableIndex];
}
