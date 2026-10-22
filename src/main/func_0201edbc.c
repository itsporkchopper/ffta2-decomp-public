#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3;
} S;
extern S data_02126020;

extern u32 func_0201ed70(void);
extern void func_02113ddc(u32 a);
extern void func_02008ba8(void);
extern void func_02003500(void);
extern void func_020074bc(u32 a);
extern void func_02008c78(u32 a);

void func_0201edbc(void)
{
    data_02126020.f0 = func_0201ed70();
    if (!(data_02126020.f0 & 1)) {
        data_02126020.f3 = 0;
    } else {
        if (++data_02126020.f3 > 0x3c) {
            data_02126020.f0 = data_02126020.f0 & ~1;
            data_02126020.f2 = 0;
            data_02126020.f3 = 0;
        }
    }
    if (data_02126020.f1 != 0) {
        return;
    }
    if (data_02126020.f0 == 0) {
        return;
    }
    func_02113ddc(0);
    func_02008ba8();
    func_02003500();
    *(vu32 *)0x04001000 &= ~0x10000;
    func_02008ba8();
    func_02008ba8();
    func_020074bc(300);
    func_02008c78(*(u32 *)0x027ffc20 + 1);
}
