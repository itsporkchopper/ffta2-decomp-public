#include "types.h"
extern u8 *func_020672ec(void);
extern void func_0205ef58(u8 *a);

void func_0206e2d8(void)
{
    func_0205ef58(func_020672ec() + 0x1b8 + 0x9c00);
}
