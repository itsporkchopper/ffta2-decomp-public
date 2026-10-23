#include "types.h"
extern void func_0203c288(void);
void func_02047f38(s32 *p)
{
    if (*p == 0) {
        return;
    }
    func_0203c288();
    *p = 0;
}
