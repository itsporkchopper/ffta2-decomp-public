#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; s16 f6; u8 p8[2]; u16 fa; u8 pc[4]; u32 f10; u32 f14; u16 f18; u16 f1a; u32 f1c; } G;
extern G data_ov013_021381e0;
extern u8 data_ov013_0213c24c[];
extern s32 data_ov013_0213d14c;
extern s32 data_ov013_0213d16c;
extern u8 data_ov013_021381b0[];

extern void func_ov013_02135688(void);
extern void func_ov013_0213300c(s32 a);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_ov013_02135af4(s32 a, s32 b, s32 c);
extern u32 func_0201eb88(s32 a);
extern void func_ov013_02132fdc(s32 a);
extern void func_ov013_02134e80(void *f, void *d, u32 mode);
extern void func_ov013_021331d0(void);

#pragma opt_propagation off
void func_ov013_0213320c(s32 mode)
{
    switch (mode) {
    case 0:
    {
        if (data_ov013_021381e0.f4 == 0) {
            func_ov013_02135688();
        } else {
            data_ov013_021381e0.fa++;
            func_ov013_0213300c(1);
            func_02009594(data_ov013_0213c24c, 0, 0xf00);
            func_ov013_02135af4(4, data_ov013_021381e0.fa, data_ov013_021381e0.f4);
        }
        data_ov013_021381e0.f14 = func_0201eb88(0) % 30 + 0xf0;
        func_ov013_02132fdc(1);
    }
        break;
    case 1:
    {
        s32 z = 0;
        s32 m = z - 1;
        s32 *p = &data_ov013_0213d14c;
        s32 *q = &data_ov013_0213d16c;
        *p = z; *q = m;
        func_ov013_02134e80(func_ov013_021331d0, data_ov013_021381b0, z);
        data_ov013_021381e0.f14 = func_0201eb88(0) % 30 + 0xb4;
        func_ov013_02132fdc(3);
    }
        break;
    }
}
