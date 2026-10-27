#include "types.h"

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    volatile u32 f : 1;
    u32 hi : 9;
} O;

typedef struct Q {
    u32 a;
    u8 *p;
} Q;

extern u8 *func_020cb288(u32 a);
extern O *func_020b1888(void *a, u32 b);
extern void func_020b0b90(O *o, u32 a);
extern void func_020b0b7c(O *o, u32 a);
extern void func_ov007_0213622c(u8 *a, u8 *b, u32 c, u32 d);
extern u32 func_ov007_0213e2a4(u32 a);
extern u8 (data_ov007_02142383)[];
extern u8 (data_ov007_02142308)[];
extern Q (data_ov007_021424d0)[][3];
extern u8 (data_ov007_02142770)[];
extern u8 (data_ov007_02142778)[];
extern u8 (data_ov007_02142970)[];

#define G(id) func_020b1888(a + 0x24, id)

void func_ov007_02138c00(u8 *a, s32 b)
{
    u32 r6;
    s32 r5;
    s32 i;
    O *o;
    O *r4;
    u8 *p9;
    Q *q;

    r5 = a[0x84];
    if (r5 == 4) {
        if (func_020cb288(*(u16 *)(a + 0x86))[0] == 4) {
            r5 = 6;
        }
    }
    p9 = data_ov007_02142383 + r5 * 4;
    i = 0;
    goto c1;
b1:
    o = G(data_ov007_02142308[i]);
    if (b != 0) {
        u32 x = p9[i];
        switch (x) {
        case 0xfe:
            o->f = 1;
            break;
        case 0xff:
            o->f = 0;
            break;
        default:
            o->f = 1;
            func_020b0b90(o, x);
            break;
        }
    } else {
        o->f = 0;
    }
    i++;
c1:
    if (i < 4) goto b1;
    q = data_ov007_021424d0[r5];
    i = 0;
    goto c2;
b2:
    {
        u8 *descriptor = q[i].p;
        u32 flag = b != 0 ? q[i].a : 0;
        u32 count = descriptor[0];
        descriptor += 2;
        func_ov007_0213622c(a, descriptor, count, flag);
    }
    i++;
c2:
    if (i < 3) goto b2;
    G(0x3f)->f = 0;
    r4 = G(0x3e);
    if (r5 == 0 || r5 == 7) {
        r5 = 0;
    } else {
        r6 = func_ov007_0213e2a4(*(u16 *)(a + 0x86));
        r5 = (r6 != 0) ? 1 : 0;
    }
    r4->f = r5;
    if (r5 != 0) {
        func_020b0b90(r4, data_ov007_02142770[r6]);
        func_020b0b7c(r4, data_ov007_02142778[r6]);
    }
    G(data_ov007_02142308[0])->f = (r5 == 0) ? 1 : 0;
    if (data_ov007_02142970[0] == 2) {
        G(0x3d)->f = 0;
    }
}
