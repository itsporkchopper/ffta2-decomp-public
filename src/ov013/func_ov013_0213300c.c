#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; u16 f6; u8 p8[2]; u16 fa; u8 pc[4]; u32 f10; u8 f14; u8 f15; u16 f16; u32 f18; u32 f1c; } G;
extern G data_ov013_021381e0;
extern struct { u8 p[0x15]; u8 f15; u16 f16; } data_ov013_0213d150;

extern void func_ov013_02133008(void);
extern void func_ov013_02135658(void);
extern s32 MATH_CountPopulation(void);
extern void func_ov013_02138080(void *a, void *b, s32 c, s32 d, s32 e, u8 f);

void func_ov013_0213300c(void *a)
{
    data_ov013_0213d150.f16++;
    func_ov013_02135658();
    data_ov013_0213d150.f15 = MATH_CountPopulation() - 1;
    func_ov013_02138080(func_ov013_02133008, &data_ov013_0213d150, 0x18, 0x400563, data_ov013_021381e0.fa, a != 0);
}
