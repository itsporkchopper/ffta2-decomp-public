#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_02061488(void *, s32);
void func_0206d578(s32 a)
{
    func_02061488(Battle_GetContext() + 0x1b8 + 0x9c00, a);
}
