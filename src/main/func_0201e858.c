#include "types.h"

typedef struct K {
    u16 f0, f2, f4, f6, f8;
    s8 fa; u8 fb; u8 fc; u8 fd; u16 fe; s16 f10; u32 f14;
} K;
extern K data_02125fe4;
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_0201eab4(s32 a);

void func_0201e858(void)
{
    K *k;
    func_02009594(&data_02125fe4, 0, 0x18);
    k = &data_02125fe4;
    k->fc = 0x10;
    k->fd = 4;
    k->fe = 0xff0;
    k->f8 = 0x2fff;
    k->f14 = 0;
    func_0201eab4(0);
}
