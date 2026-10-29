#include "types.h"

typedef struct {
    u8 pad0[0x98];
    u8 *p;
    u32 sz;
    u8 pada0[0x20];
    s32 flags;
} S;

extern volatile S data_0212903c[];
extern s32 data_02128fb8[];
extern u8 *volatile data_02129038;
extern void func_02009594(void *, u32, u32);
extern void func_0201b1fc(void);
extern u8 *func_0201f134(u32, u32, u32, u32);

void func_02041e88(void)
{
    s32 i;
    u8 *p;
    func_02009594((void *)data_0212903c, 0, 0x86c);
    i = 0;
    goto cond;
body:
    data_02128fb8[i] = -1;
    i++;
cond:
    if (i < 0x20) goto body;
    func_0201b1fc();
    p = func_0201f134(1, 0x59800, 1, 1);
    data_0212903c[0].p = p;
    data_0212903c[0].sz = 0x7800;
    data_0212903c[1].p = (u8 *)((u32)p + 0x7800);
    data_0212903c[1].sz = 0x34000;
    data_0212903c[2].p = (u8 *)((u32)p + 0x3b800);
    data_0212903c[2].sz = 0x7800;
    data_0212903c[3].p = (u8 *)((u32)p + 0x43000);
    data_0212903c[3].sz = 0x7800;
    data_0212903c[4].p = (u8 *)((u32)p + 0x4a800);
    data_02129038 = p;
    data_0212903c[4].sz = 0x7800;
    data_0212903c[5].p = (u8 *)((u32)p + 0x52000);
    data_0212903c[5].sz = 0x7800;
    data_0212903c[6].p = 0;
    data_0212903c[6].sz = 0x41800;
    data_0212903c[6].flags |= 0x40;
    data_0212903c[8].p = 0;
    data_0212903c[8].sz = 0x4b000;
    data_0212903c[8].flags |= 0x40;
    data_0212903c[7].p = p;
    data_0212903c[7].sz = 0x59800;
    data_0212903c[9].p = p;
    data_0212903c[9].sz = 0x59800;
    data_0212903c[9].flags |= 0x40;
    data_0212903c[10].p = 0;
    data_0212903c[10].sz = 0;
}
