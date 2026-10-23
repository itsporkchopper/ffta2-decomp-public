#include "types.h"
extern void func_0202ba84(void);
extern void func_ov000_01fff110(u8 *p, u32 a);
u8 *func_0204a390(u8 *p, u32 a)
{
    func_0202ba84();
    func_ov000_01fff110(p + 0x50, a);
    func_ov000_01fff110(p + 0x60, a);
    func_ov000_01fff110(p + 0x70, a);
    return p + 0x90;
}
