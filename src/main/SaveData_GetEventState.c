#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *SaveData_GetEventState(void)
{
    return SaveData_GetMainBlock() + 0x274 + 0x2400;
}
