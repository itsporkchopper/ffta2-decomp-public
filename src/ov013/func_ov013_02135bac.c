#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_02009650(void *src, void *dst, u32 n);
extern void func_02007b7c(void *a, u32 b);
extern void func_02007ba0(void);
extern s32 func_ov013_02135198(void);
extern u32 data_ov013_0213e560;
extern u32 data_ov013_0213e564;
extern u32 data_ov013_0213e57c;
extern u8 data_ov013_0213e4a0[];

s32 func_ov013_02135bac(u32 a, void *b)
{
    data_ov013_0213e560 = 0xc0;
    data_ov013_0213e564 = 0x20;
    data_ov013_0213e57c = a;
    func_ov013_02134a04(3);
    switch (a) {
    case 1:
    case 3:
    case 5:
        func_02009650(b, data_ov013_0213e4a0, 0xc0);
        func_02007b7c(data_ov013_0213e4a0, 0xc0);
        func_02007ba0();
        return func_ov013_02135198();
    }
    return 0;
}
