#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G data_0212ef14;
extern void func_02092638(void);
extern void Mem_Free(u32);
void func_020924d0(void)
{
    goto cond;
body:
    func_02092638();
cond:
    if (data_0212ef14.f0 != 0) goto body;
    if (data_0212ef14.f4 == 0) return;
    Mem_Free(data_0212ef14.f4);
    data_0212ef14.f4 = 0;
}
