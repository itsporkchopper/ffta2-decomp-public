#include "types.h"

extern u8 data_02128c5c[];
extern u8 data_02128e9c[];
extern void MI_CpuCopy8(u8 *d, u8 *s, s32 n);
extern void func_ov000_01ffd23c(u8 *p);
extern void func_ov000_01ffd268(u8 *p);

void func_02030184(u8 *o)
{
    MI_CpuCopy8(o, data_02128c5c, 0x40);
    func_ov000_01ffd23c(o);
    func_ov000_01ffd268(data_02128e9c);
}
