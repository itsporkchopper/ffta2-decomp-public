#include "types.h"
extern void MenuWidget_AssignMessageImageOrderIfAbsent(u32);
extern void func_020f5fc0(u32);
void func_020f6050(u32 x)
{
    MenuWidget_AssignMessageImageOrderIfAbsent(x);
    func_020f5fc0(x);
}
