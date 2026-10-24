#include "types.h"
extern void func_020951fc();
extern void func_02094eb4();
void func_02095064(u8 *p)
{
    s32 i = 0;
    goto cond;
body:
    if (p[0] == 0xff) return;
    if ((p[0] & 0xe0) != 0) {
        func_020951fc(p[0] & 0xf, p[1] & 0xf, (p[1] >> 4) & 0xf);
        p += 2;
    } else {
        u8 a4 = (p[2] >> 4) & 0xf;
        func_02094eb4(p[0], p[1] & 0xf, (p[1] >> 4) & 0xf, p[2] & 0xf, a4);
        p += 3;
    }
    if (p[0] == 0xff) return;
    i++;
cond:
    if (i < 0x22) goto body;
}
