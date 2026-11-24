#include "types.h"
extern u16 *SaveData_GetEventState(void);
u16 func_020d3bc0(void)
{
    return SaveData_GetEventState()[1];
}
