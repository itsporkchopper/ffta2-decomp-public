#include "types.h"

extern u16 data_ov013_0213e460;
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02135198(void);

void func_ov013_0213514c(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        func_ov013_02134a14(v);
        return;
    }
    func_ov013_02134a04(1);
    if (data_ov013_0213e460 == 0) return;
    if (func_ov013_02135198() != 0) return;
    func_ov013_02134a04(9);
}
