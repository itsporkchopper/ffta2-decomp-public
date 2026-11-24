#include "types.h"
extern u8 *SaveData_GetEventState(void);
u8 func_020d3b40(void)
{
    return SaveData_GetEventState()[4];
}
