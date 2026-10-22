#include "types.h"

extern u8 data_021261e4[];
extern void func_0200c428(u8 *s, u32 v);
extern void func_0200c56c(u8 *s, u32 a, u32 b);
extern void func_0200c470(u8 *s);

void func_0201f814(u32 v, u32 a, u32 b)
{
    func_0200c428(data_021261e4, v);
    func_0200c56c(data_021261e4, a, b);
    func_0200c470(data_021261e4);
}
