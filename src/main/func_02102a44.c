#include "types.h"
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G data_02131cf0;
typedef struct { u8 b[8]; } T;
extern T data_02131d04[];
extern void func_02009594(void *p, u32 v, u32 n);
void func_02102a44(u32 a, s32 b)
{
    if (b < 0) {
        b = 0x7f;
    }
    func_02009594(&data_02131d04[a], 0xc0, (u8)(b - a + 1) * 8);
    data_02131cf0.f10 = a;
}
