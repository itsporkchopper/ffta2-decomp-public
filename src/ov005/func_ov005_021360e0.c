#include "types.h"

typedef struct S { u8 pad[8]; s32 a; s32 b; } S;
extern S *data_ov005_02138dc0;
extern u8 *func_020cb7a8(u32);
extern u8 *func_020cb688(u32);
extern void func_ov005_02135c10(u32);

void func_ov005_021360e0(s32 a)
{
    u8 *p = func_020cb7a8(*(u32 *)((u8 *)data_ov005_02138dc0 + 0x3e8));
    data_ov005_02138dc0->a = p[6];
    data_ov005_02138dc0->b = p[7];
    func_ov005_02135c10(0x20);
    switch (a) {
    case 2:
        func_ov005_02135c10(func_020cb688(2)[6]);
        func_ov005_02135c10(func_020cb688(1)[6]);
        func_ov005_02135c10(func_020cb688(3)[6]);
        func_ov005_02135c10(0xd);
        break;
    case 5:
        func_ov005_02135c10(func_020cb688(5)[6]);
        func_ov005_02135c10(func_020cb688(4)[6]);
        func_ov005_02135c10(func_020cb688(6)[6]);
        func_ov005_02135c10(func_020cb688(7)[6]);
        break;
    }
}
