#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    u8 *p;
} G;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32 v);
extern G data_ov013_0213f5c0;

u16 func_ov013_021366bc(void)
{
    u32 s = func_02008b2c();
    u32 r;
    if (data_ov013_0213f5c0.p != 0) {
        r = *(u32 *)(data_ov013_0213f5c0.p + 0x14c);
    } else {
        r = 0;
    }
    func_02008b40(s);
    return r;
}
