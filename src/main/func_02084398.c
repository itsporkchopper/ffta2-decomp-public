#include "types.h"
extern s32 func_0201f568(void);
extern void func_02084738(s32);
void func_02084398(s32 a)
{
    if (a == 2 && func_0201f568() == 0) goto z;
    if (a != 3) goto n;
z:
    func_02084738(0);
    return;
n:
    if (a == 2 && func_0201f568() == 8) goto t;
    if (a != 7) goto o;
t:
    func_02084738(2);
    return;
o:
    func_02084738(1);
}
