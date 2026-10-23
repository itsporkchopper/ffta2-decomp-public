#include "types.h"
extern u8 *func_020672ec(void);
extern void func_020ecdf4(u8 *, u32, u32, u32, u32, u32, u32);
void func_0206dc48(u32 a, u32 b, u32 c, u32 d, u16 e, u8 f)
{
    func_020ecdf4(func_020672ec() + 0xc5e0, a, b, c, d, e, f);
}
