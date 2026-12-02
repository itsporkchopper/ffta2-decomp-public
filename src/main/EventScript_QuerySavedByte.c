#include "types.h"

extern u8 SaveData_GetByteVariable(u32 variableIndex);

u8 EventScript_QuerySavedByte(u32 variableIndex)
{
    return SaveData_GetByteVariable(variableIndex);
}
