#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G data_0212eec8;
extern void func_02091074();
extern u32 Task_Create();
void func_020912b8(void)
{
    data_0212eec8.f4 = Task_Create(2, func_02091074, 0, 0x82);
}
