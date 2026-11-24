#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_0205ef58(u8 *a);

void func_0206e2d8(void)
{
    func_0205ef58(Battle_GetContext() + 0x1b8 + 0x9c00);
}
