#include "types.h"

extern void func_02008d50(void *p);
extern void func_0201d64c(s32 v);

s32 func_0210d28c(void)
{
    u8 buf[0x54];
    s32 r;
    func_02008d50(buf);
    r = 0;
    switch (buf[0]) {
    case 1:
        r = 0;
        break;
    case 2:
        r = 3;
        break;
    case 3:
        r = 1;
        break;
    case 5:
        r = 2;
        break;
    }
    if (r == 1) r = 0;
    func_0201d64c(r);
    return r;
}
