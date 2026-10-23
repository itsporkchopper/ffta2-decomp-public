#include "types.h"
#pragma opt_propagation off

typedef struct {
    u8 pad0[0x98];
    u32 a98;
    u32 a9c;
    u8 pada0[0x20];
    s32 flags;
} S;

extern S data_0212903c[];
extern s32 data_02128fb8[];
extern u32 data_02129038;
extern void func_02009594(void *, u32, u32);
extern void func_0201b1fc(void);
extern u8 *func_0201f134(u32, u32, u32, u32);

void func_02041e88(void)
{
    s32 i;
    u8 *p;
    u32 *q;
    u32 a = 0x7800;
    u32 b = 0x34000;
    u32 c = 0x4b000;
    func_02009594(data_0212903c, 0, 0x86c);
    i = 0;
    goto cond;
body:
    data_02128fb8[i] = -1;
    i++;
cond:
    if (i < 0x20) goto body;
    func_0201b1fc();
    p = func_0201f134(1, 0x59800, 1, 1);
    q = &data_02129038;
    data_0212903c[0].a98 = (u32)p;
    data_0212903c[0].a9c = a;
    data_0212903c[1].a98 = (u32)p + 0x7800;
    data_0212903c[1].a9c = b;
    data_0212903c[2].a98 = (u32)p + 0x3b800;
    data_0212903c[2].a9c = a;
    data_0212903c[3].a98 = (u32)p + 0x43000;
    data_0212903c[3].a9c = a;
    data_0212903c[4].a98 = (u32)p + 0x4a800;
    *q = (u32)p;
    data_0212903c[4].a9c = a;
    data_0212903c[5].a98 = (u32)p + 0x52000;
    data_0212903c[5].a9c = a;
    data_0212903c[6].a98 = 0;
    data_0212903c[6].a9c = b + 0xd800;
    data_0212903c[6].flags |= 0x40;
    data_0212903c[8].a98 = 0;
    data_0212903c[8].a9c = c;
    data_0212903c[8].flags |= 0x40;
    data_0212903c[7].a98 = (u32)p;
    data_0212903c[7].a9c = c + 0xe800;
    data_0212903c[9].a98 = (u32)p;
    data_0212903c[9].a9c = c + 0xe800;
    data_0212903c[9].flags |= 0x40;
    data_0212903c[10].a98 = 0;
    data_0212903c[10].a9c = 0;
}
