#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_02067174(void *, u32);
extern u32 data_02129a88;
void func_020832b8(u32 a)
{
    func_02067174(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    data_02129a88 = 0;
}
