#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    u8 *p;
} G;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32 v);
extern G data_ov013_0213f5c0;

u16 func_ov013_0213668c(void)
{
    u32 s = func_02008b2c();
    u16 r;
    if (data_ov013_0213f5c0.p != 0) {
        r = *(u16 *)(data_ov013_0213f5c0.p + 0x150);
    } else {
        r = 0;
    }
    func_02008b40(s);
    return r;
}
