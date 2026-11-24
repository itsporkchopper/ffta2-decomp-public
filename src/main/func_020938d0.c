#include "types.h"
typedef struct { s32 f[8]; } G;
extern G data_0212ef38;
extern void Mem_Free();
extern void ScriptVm_Destroy();
void func_020938d0(void)
{
    if (data_0212ef38.f[0] != -1) Mem_Free(data_0212ef38.f[0]);
    if (data_0212ef38.f[1] != -1) Mem_Free(data_0212ef38.f[1]);
    if (data_0212ef38.f[7] != -1) ScriptVm_Destroy(data_0212ef38.f[7]);
    if (data_0212ef38.f[2] != -1) Mem_Free(data_0212ef38.f[2]);
    data_0212ef38.f[0] = -1;
    data_0212ef38.f[1] = -1;
    data_0212ef38.f[2] = -1;
    data_0212ef38.f[3] = -1;
    data_0212ef38.f[4] = -1;
    data_0212ef38.f[5] = -1;
    data_0212ef38.f[6] = -1;
    data_0212ef38.f[7] = -1;
}
