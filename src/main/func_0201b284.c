#include "types.h"

extern u32 func_02009eec(u32 a);
extern void func_0201b63c(void);
extern void func_0201bdb4(void);
extern void func_0201d240(void);
extern void func_0200a0bc(u32 a);

void func_0201b284(void)
{
    while (func_02009eec(0) != 0) {
    }
    func_0201b63c();
    func_0201bdb4();
    func_0201d240();
    func_0200a0bc(0);
}
