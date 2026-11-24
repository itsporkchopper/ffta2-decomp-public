#include "types.h"
extern u8 *SaveData_GetEventState(void);
void func_020d3b2c(u8 v)
{
    SaveData_GetEventState()[4] = v;
}
