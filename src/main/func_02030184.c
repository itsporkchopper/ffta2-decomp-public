#include "types.h"

extern u8 data_02128c5c[];
extern u8 data_02128e9c[];
extern void func_02009650(u8 *d, u8 *s, s32 n);
extern void func_ov000_01ffd23c(u8 *p);
extern void func_ov000_01ffd268(u8 *p);

void func_02030184(u8 *o)
{
    func_02009650(o, data_02128c5c, 0x40);
    func_ov000_01ffd23c(o);
    func_ov000_01ffd268(data_02128e9c);
}
