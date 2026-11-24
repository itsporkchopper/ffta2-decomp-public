#include "types.h"
typedef struct { u32 a0; u32 a1; u32 a2; void *f0c; } S;
extern S data_0212eed0;
extern void Mem_Free(void *p);
void func_02091868(void)
{
    if (data_0212eed0.f0c == 0) return;
    Mem_Free(data_0212eed0.f0c);
    data_0212eed0.f0c = 0;
}
