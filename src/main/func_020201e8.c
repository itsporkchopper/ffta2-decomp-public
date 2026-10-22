#include "types.h"

extern s32 data_021277d4;
extern s32 data_021277bc;
extern u8 data_021277f0[];
extern u8 *data_02127790;
extern u8 data_02127778[];
extern u8 data_02127780[];

extern s32 func_0200c56c(u8 *o, u8 *p, s32 n);
extern void func_02008e98(void);
extern void func_02020154(u8 *a, u8 *b, u8 *c, u8 *d, u8 *e);

void func_020201e8(void)
{
    s32 r;
    s32 n;
    s32 m = data_021277d4;
    n = data_021277bc;
    if (n >= m) {
        n = m;
    }
    r = func_0200c56c(data_021277f0, data_02127790, n);
    if (r == -1) {
        func_02008e98();
        return;
    }
    func_02020154(data_02127790, (u8 *)(*(u32 *)&data_02127790 + 0x2c80), (u8 *)(*(u32 *)&data_02127790 + 0x2480), data_02127780, data_02127778);
    data_021277bc -= r;
}
