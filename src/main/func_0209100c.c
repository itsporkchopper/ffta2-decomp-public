#include "types.h"
extern void *data_0212eec8;
extern void func_02091538();
extern void Mem_Free();
void func_0209100c(void)
{
    if (data_0212eec8 == 0) return;
    func_02091538();
    Mem_Free(data_0212eec8);
    data_0212eec8 = 0;
}
