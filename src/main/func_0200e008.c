#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 f18;
} T;

extern T data_02120a0c;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

u32 func_0200e008(void)
{
    u32 s = func_02008b2c();
    if (data_02120a0c.f18 != 0) {
        func_02008b40(s);
        return 0;
    }
    data_02120a0c.f18 = 1;
    func_02008b40(s);
    return 1;
}
