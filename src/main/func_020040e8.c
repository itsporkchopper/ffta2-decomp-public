#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_020040e8(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[9]);
    data_0211e8e4[9] = m;
    if (m > 0x80) goto hi;
    if (m >= 0x80) goto L80;
    if (m > 4) goto end;
    if (m < 0) goto end;
    switch (m) { case 0: goto end; }
    switch (m) { case 4: goto L4; }
    goto end;
hi:
    switch (m) { case 0x180: goto L180; }
    goto end;
L4:
    *(vu8 *)0x04000242 = 0x84;
    goto end;
L180:
    *(vu8 *)0x04000249 = 0x81;
L80:
    *(vu8 *)0x04000248 = 0x81;
end:
    func_02003690(data_0211e8e4[0]);
}
