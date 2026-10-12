#include "types.h"

extern u8 *data_ov005_02138dc0;
extern void func_021025a8(u8 *, u32, u32);

void func_ov005_021334c4(u32 a)
{
    func_021025a8(data_ov005_02138dc0 + 0xb4, 0, a);
    func_021025a8(data_ov005_02138dc0 + 0xdc, 2, a);
    func_021025a8(data_ov005_02138dc0 + 0x104, 2, a);
    func_021025a8(data_ov005_02138dc0 + 0x12c, 0, a);
}
