#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern u16 func_ov013_021358f0(u16 a);
extern u16 data_ov013_0213e568;
extern u16 data_ov013_0213e56c;

u16 func_ov013_021358c0(void)
{
    func_ov013_02134a04(1);
    data_ov013_0213e56c = func_ov013_021358f0(data_ov013_0213e568);
    return data_ov013_0213e56c;
}
