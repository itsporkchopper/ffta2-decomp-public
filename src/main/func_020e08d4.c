#include "types.h"
typedef struct { u32 pad[6]; void *f18; } G;
extern G data_02131644;
extern void func_020e0950(void *);
extern void UiObj_ShowTree(void *);
void func_020e08d4(void *a)
{
    if (data_02131644.f18 == 0) return;
    func_020e0950(a);
    UiObj_ShowTree(data_02131644.f18);
}
