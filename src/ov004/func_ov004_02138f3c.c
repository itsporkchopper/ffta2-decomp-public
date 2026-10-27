#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*fn)(int); } O;
typedef struct { u16 a; u16 b; u32 c; u32 h; } E;

extern void func_ov004_02139fd8(void);
extern int func_020e8b6c(void);
extern int func_020b59a8(int, int, int);
extern u32 func_ov004_0213374c(u32, u32);
extern void func_ov004_0213398c(u32, int, int, int);
extern void func_ov004_021338ec(u32, int, int, int, int);
extern int func_ov004_02133978(u32);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov004_02138f3c(O *o)
{
    int ra;
    int i;
    E *q;
    int y;
    u32 h;
    int rb;
    E *e = (E *)(data_ov004_0213e0c8.p + 0xa10);
    int cnt;
    int j;

    func_ov004_02139fd8();
    i = 1;
    y = (s32)(0x90u - (u32)((s32)(((u32)func_020e8b6c() - 1u) * 0x30u) / 2));
    goto c1;
b1:
    q = &e[i];
    q->a = 1;
    q->b = 1;
    {
        int c = *(s8 *)(data_ov004_0213e0c8.p + i * 0x118 + 0x127);
        if (c == 0x20) {
            ra = func_020b59a8(1, 0, 0x57);
            rb = func_020b59a8(1, 0, 0x53);
        } else {
            int k = *(u8 *)(*(u8 **)(data_ov004_0213e0c8.p + 0x958) + c * 0x30 + 0x2d);
            ra = func_020b59a8(0, k, 0x58);
            rb = func_020b59a8(0, k, 0x55);
        }
    }
    h = func_ov004_0213374c((u16)rb, (u16)ra);
    e[i].h = h;
    func_ov004_0213398c(h, (s16)y, 0x94, -100);
    func_ov004_021338ec(h, q->a, 2, 0, 1);
    y = (s32)((u32)y + 0x30u);
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
    for (;;) {
        cnt = 1;
        j = 1;
        goto c2;
b2:
        if (func_ov004_02133978(e[j].h) == 1) cnt++;
        j++;
c2:
        if (j < func_020e8b6c()) goto b2;
        if (cnt == func_020e8b6c()) return;
        o->fn(1);
    }
}
