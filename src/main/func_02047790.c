#include "types.h"
extern BOOL func_02047768(void);
void func_02047790(void *self)
{
    do {
        (*(void (**)(s32))((u8 *)self + 0xc))(1);
    } while (func_02047768() == 0);
}
