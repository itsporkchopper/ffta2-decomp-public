#include "types.h"
extern u16 *SaveData_GetEventState(void);
void func_020d3bd0(u16 v)
{
    SaveData_GetEventState()[1] = v;
}
