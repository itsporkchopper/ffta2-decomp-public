#include "types.h"
extern u16 *SaveData_GetEventState(void);
void func_020d3a6c(u16 v)
{
    *SaveData_GetEventState() = v;
}
