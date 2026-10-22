#include "types.h"

extern s32 func_020f1aac(void);
extern s32 func_020f1b68(void);
extern u16 *func_020f1a50(s32);
extern s32 func_0210a3d0(u16);
extern void func_02112168(u32);

void func_ov011_0213eb10(void) {
    s32 i;
    u16 n;
    s32 min;
    u32 best;
    min = 0x400;
    n = func_020f1aac() + func_020f1b68();
    best = 0x19c;
    i = 0;
    goto cond;
body:
    {
        u16 *p = func_020f1a50(i);
        s32 v = func_0210a3d0(*p);
        if (v < min) {
            best = *p;
            min = v;
        }
    }
    i++;
cond:
    if (i < n) goto body;
    func_02112168(best);
}
