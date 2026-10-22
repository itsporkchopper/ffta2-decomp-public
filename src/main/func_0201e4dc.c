#include "types.h"

extern u32 data_02125fdc;
extern u32 func_0210d460(void);
extern void func_0201e490(void);

void func_0201e4dc(void)
{
    data_02125fdc = func_0210d460();
    func_0201e490();
}
