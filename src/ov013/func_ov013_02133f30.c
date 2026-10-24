#include "types.h"
#pragma opt_propagation off

typedef struct { u8 p0[8]; u16 f8; u16 fa; u8 pc[0x10]; s32 f1c; } G;
extern G data_ov013_021381e0;
extern s32 data_ov013_02138208;
extern s32 data_ov013_02138204;

extern s32 func_ov013_02135668(void);
extern void func_ov013_02132fdc(s32 a);
extern s32 func_ov013_021358c0(void);
extern void func_ov013_02135af4(s32 a, s32 b, s32 c);

void func_ov013_02133f30(void)
{
    s32 r = func_ov013_02135668();
    s32 t = data_ov013_021381e0.f1c;
    data_ov013_02138208 = r;
    data_ov013_02138204 = t;
    if (r != 7) {
        if (r == 9) func_ov013_02132fdc(4);
        return;
    }
    {
        s32 q = func_ov013_021358c0();
        data_ov013_021381e0.fa++;
        func_ov013_02135af4(4, data_ov013_021381e0.fa, q);
    }
}
