#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G data_0212eec8;
extern void Task_KillById(s32);
void func_020912e4(void)
{
    Task_KillById(0x82);
    data_0212eec8.f4 = 0;
}
