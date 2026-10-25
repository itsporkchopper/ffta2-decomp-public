#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct { u8 type; u8 b1; u16 cnt; u16 f4; u16 f6; u16 *ptr; } E;
typedef struct { u8 n; u8 pad; u16 buf[0x201]; E e[3]; } G;

extern u32 func_020f872c(u32 a);
extern u32 func_021064cc(u32 a);
extern void func_ov007_02137d14(G *g, u32 m);
extern void func_ov007_021366f0(E *e, u32 a, u32 b);
extern void func_ov007_02136564(E *e, u32 a, u32 b);
extern u8 data_ov007_02142970[];

void func_ov007_02137fc4(u8 *p, u16 *arr)
{
    u32 r;
    s32 i;
    u32 m;
    m = p[0x84];
    if (data_ov007_02142970[0] == 0) {
        r = func_020f872c(m);
    } else {
        r = func_021064cc(m);
    }
    func_ov007_02137d14(*(G **)(p + 0xa8), p[0x84]);
    switch (p[0x84]) {
    case 1:
    case 2:
        i = 0;
        goto c1;
b1:
        func_ov007_021366f0(&(*(G **)(p + 0xa8))->e[i], r, arr ? arr[i] : 0xffff);
        i++;
c1:
        if (i < (*(G **)(p + 0xa8))->n) goto b1;
        break;
    case 0:
    case 4:
    case 5:
        i = 0;
        goto c2;
b2:
        func_ov007_02136564(&(*(G **)(p + 0xa8))->e[i], r, arr ? arr[i] : 0xffff);
        i++;
c2:
        if (i < (*(G **)(p + 0xa8))->n) goto b2;
        break;
    case 3:
        break;
    }
}
