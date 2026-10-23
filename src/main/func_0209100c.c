#include "types.h"
extern void *data_0212eec8;
extern void func_02091538();
extern void func_0201f188();
void func_0209100c(void)
{
    if (data_0212eec8 == 0) return;
    func_02091538();
    func_0201f188(data_0212eec8);
    data_0212eec8 = 0;
}
