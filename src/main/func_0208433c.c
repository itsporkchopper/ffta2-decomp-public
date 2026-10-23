#include "types.h"
typedef struct { u8 pad0[2]; u16 f2; u8 pad[4]; u32 f8; u8 pad2[0x10]; u16 *f1c; } G;
extern u8 data_0211c9d0[];
extern G data_0212e4b0;
extern u32 func_0201fe38(void *);
extern u32 func_0201fea0(void);
extern u16 *func_02084244();
extern void func_0201ffa4(u32, u16 *, u32);
extern void func_0201ffe8(u32);
void func_0208433c(void)
{
    u32 h = func_0201fe38(data_0211c9d0);
    data_0212e4b0.f8 = func_0201fea0();
    data_0212e4b0.f1c = func_02084244();
    func_0201ffa4(h, data_0212e4b0.f1c, data_0212e4b0.f8);
    data_0212e4b0.f2 = *data_0212e4b0.f1c;
    func_0201ffe8(h);
}
