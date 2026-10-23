#include "types.h"

extern u32 data_ov013_0213e57c;
extern u32 data_ov013_0213d200;
extern u8 data_ov013_0213dc40[];
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern void func_ov013_02135ca4(void);
extern void func_ov013_02135cc0(void);
extern s32 func_ov013_02135440(void);
extern s32 func_ov013_021374d8(void *a, s32 b, s32 c, s32 d, s32 e);

#pragma opt_propagation off
void func_ov013_02135354(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    s32 r;
    if (v != 0) {
        if (v == 0xf || v == 0x9 || v == 0xd) return;
        func_ov013_02134a14(v);
        func_ov013_02135ca4();
        return;
    }
    switch (*(u16 *)(a + 4)) {
    case 10:
        if (data_ov013_0213e57c == 3) {
            if (data_ov013_0213d200 == 6) return;
            if (data_ov013_0213d200 == 4) {
                if (func_ov013_02135440() != 0) return;
                func_ov013_02135cc0();
                return;
            }
            goto def;
        } else if (data_ov013_0213e57c == 5) {
            { s32 a3=3; r = func_ov013_021374d8(data_ov013_0213dc40, 0xd, a3, 0xc, 1);}
            if (r != 0) {
                func_ov013_02134a14(r);
                func_ov013_02135cc0();
                return;
            }
            func_ov013_02134a04(5);
            return;
        }
def:
        func_ov013_02134a04(4);
        break;
    case 11:
    case 12:
    case 13:
        break;
    }
}
