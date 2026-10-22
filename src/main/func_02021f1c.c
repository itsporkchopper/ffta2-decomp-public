#include "types.h"

extern void func_02021e60(void *);

void func_02021f1c(u8 *p)
{
    if (p == 0) return;
    func_02021e60(p);
    func_02021e60(p + 0x10);
    func_02021e60(p + 0x20);
}
