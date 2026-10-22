#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; s16 f6; u8 p8[2]; u16 fa; } G;
extern G data_ov013_021381e0;

extern void func_ov013_0213300c(s32 a);
extern u32 func_ov013_02135658(void);
extern void func_ov013_02132fdc(s32 a);
extern void func_ov013_02135cc0(void);

s32 func_ov013_02133340(s32 a)
{
    u32 r;
    s32 i;
    if (data_ov013_021381e0.f6 < a) data_ov013_021381e0.f6++;
    func_ov013_0213300c(1);
    r = func_ov013_02135658();
    i = 1;
    goto cond;
body:
    if (r & (1 << i)) {
        func_ov013_02132fdc(5);
        return 0;
    }
    i++;
cond:
    if (i < 2) goto body;
    if (data_ov013_021381e0.f6 < a) return 0;
    func_ov013_02135cc0();
    func_ov013_02132fdc(0);
    return 1;
}
