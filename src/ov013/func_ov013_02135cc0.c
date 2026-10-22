#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02135ca4(void);
extern s32 func_ov013_02135498(void);
extern s32 func_ov013_021354f0(void);
extern s32 func_ov013_02134d94(void);
extern s32 func_ov013_02134dd4(void);
extern u32 data_ov013_0213d200;
extern u32 data_ov013_0213e57c;

void func_ov013_02135cc0(void)
{
    u32 v = data_ov013_0213d200;
    if (v == 1) return;
    if (v != 6 && v != 5 && v != 4) {
    func_ov013_02134a04(3);
    func_ov013_02135ca4();
    return;}
        func_ov013_02134a04(3);
        switch (data_ov013_0213e57c) {
        case 3:
            if (func_ov013_02135498() != 0) return;
            func_ov013_02135ca4();
            return;
        case 1:
        case 5:
            if (func_ov013_021354f0() != 0) return;
            func_ov013_02135ca4();
            return;
        case 2:
            if (func_ov013_02134d94() != 0) return;
            func_ov013_02135ca4();
            return;
        case 0:
        case 4:
            if (func_ov013_02134dd4() != 0) return;
            func_ov013_02135ca4();
            return;
        }
        return;
}
