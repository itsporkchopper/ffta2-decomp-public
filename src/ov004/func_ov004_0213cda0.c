#include "types.h"

extern void func_ov004_0213cd34(int);

void func_ov004_0213cda0(void)
{
    int i = 0;
    goto c;
b:
    func_ov004_0213cd34(i);
    i++;
c:
    if (i < 6) goto b;
}
