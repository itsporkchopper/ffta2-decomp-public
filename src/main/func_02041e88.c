#include "types.h"

typedef struct {
    u8 pad0[0x98];
    u8 *p;
    u32 sz;
    u8 pada0[0x20];
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[11];
extern s32 data_02128fb8[];
extern u8 *data_02129038;
extern void MI_CpuFill8(void *, u32, u32);
extern void func_0201b1fc(void);
extern u8 *Mem_AllocFromHeap(u32, u32, u32, u32);

void func_02041e88(void)
{
    s32 i;
    u8 *p;
    MI_CpuFill8(data_0212903c, 0, 0x86c);
    i = 0;
    goto cond;
body:
    data_02128fb8[i] = -1;
    i++;
cond:
    if (i < 0x20) goto body;
    func_0201b1fc();
    p = Mem_AllocFromHeap(1, 0x59800, 1, 1);
    data_02129038 = p;
    data_0212903c[0].p = p;
    data_0212903c[0].sz = 0x7800;
    data_0212903c[1].p = p + 0x7800;
    data_0212903c[1].sz = 0x34000;
    data_0212903c[2].p = p + 0x3b800;
    data_0212903c[2].sz = 0x7800;
    data_0212903c[3].p = p + 0x43000;
    data_0212903c[3].sz = 0x7800;
    data_0212903c[4].p = p + 0x4a800;
    data_0212903c[4].sz = 0x7800;
    data_0212903c[5].p = p + 0x52000;
    data_0212903c[5].sz = 0x7800;
    data_0212903c[6].p = 0;
    data_0212903c[6].sz = 0x41800;
    data_0212903c[6].f6 = 1;
    data_0212903c[8].p = 0;
    data_0212903c[8].sz = 0x4b000;
    data_0212903c[8].f6 = 1;
    data_0212903c[7].p = p;
    data_0212903c[7].sz = 0x59800;
    data_0212903c[9].p = p;
    data_0212903c[9].sz = 0x59800;
    data_0212903c[9].f6 = 1;
    data_0212903c[10].p = 0;
    data_0212903c[10].sz = 0;
}
