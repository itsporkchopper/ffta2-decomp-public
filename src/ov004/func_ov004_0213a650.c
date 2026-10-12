#include "types.h"

extern int func_020d0f6c(int, int, int);
extern void func_020d0f7c(int, int);

int func_ov004_0213a650(int a, int b)
{
    int r = func_020d0f6c(a, b, 0);
    func_020d0f7c(r, 1);
    return r;
}
