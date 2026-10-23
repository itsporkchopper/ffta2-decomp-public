#include "types.h"
typedef struct { s32 f[8]; } G;
extern G data_0212ef38;
extern void func_0201f188();
extern void func_0203a800();
void func_020938d0(void)
{
    if (data_0212ef38.f[0] != -1) func_0201f188(data_0212ef38.f[0]);
    if (data_0212ef38.f[1] != -1) func_0201f188(data_0212ef38.f[1]);
    if (data_0212ef38.f[7] != -1) func_0203a800(data_0212ef38.f[7]);
    if (data_0212ef38.f[2] != -1) func_0201f188(data_0212ef38.f[2]);
    data_0212ef38.f[0] = -1;
    data_0212ef38.f[1] = -1;
    data_0212ef38.f[2] = -1;
    data_0212ef38.f[3] = -1;
    data_0212ef38.f[4] = -1;
    data_0212ef38.f[5] = -1;
    data_0212ef38.f[6] = -1;
    data_0212ef38.f[7] = -1;
}
