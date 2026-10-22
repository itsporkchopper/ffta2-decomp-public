#include "types.h"

extern u16 data_ov013_0213e57a;
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_021352e0(void);

typedef struct { u8 p0[2]; u16 f2; u8 p4[4]; u16 f8; u16 fa; } A;

void func_ov013_021351fc(A *a)
{
    if (a->f2 != 0) {
        func_ov013_02134a14(a->f2);
        if (a->f2 == 0xc) {
            func_ov013_02134a04(9);
        } else if (a->f2 == 0xb) {
            func_ov013_02134a04(9);
        } else if (a->f2 == 1) {
            func_ov013_02134a04(8);
        } else {
            func_ov013_02134a04(9);
        }
        return;
    }
    if (a->f8 == 8) return;
    if (a->f8 == 7) {
        func_ov013_02134a04(4);
        if (func_ov013_021352e0() == 0) {
            func_ov013_02134a04(3);
            return;
        }
        data_ov013_0213e57a = a->fa;
        return;
    }
    if (a->f8 == 6) return;
    if (a->f8 == 9) {
        func_ov013_02134a14(0x14);
        func_ov013_02134a04(9);
        return;
    }
    if (a->f8 == 0x1a) return;
    func_ov013_02134a04(9);
}
