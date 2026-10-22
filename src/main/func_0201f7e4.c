#include "types.h"

typedef struct {
    u8 pad[0x24];
    s32 a;
    s32 b;
} S;
extern S data_021261e4;
extern void func_0200c428(S *s, u32 v);
extern void func_0200c470(S *s);

s32 func_0201f7e4(u32 v)
{
    s32 d;
    func_0200c428(&data_021261e4, v);
    d = data_021261e4.b - data_021261e4.a;
    func_0200c470(&data_021261e4);
    return d;
}
