#include "types.h"
extern u16 *SaveData_GetEventState(void);
u16 func_020d3a5c(void)
{
    return *SaveData_GetEventState();
}
