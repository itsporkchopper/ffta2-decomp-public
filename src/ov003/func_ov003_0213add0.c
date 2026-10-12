#include "types.h"

extern s32 data_021318a8;
extern void func_ov003_0213a978(void);
extern void func_ov003_0213a920(u32 a);
extern void func_ov003_0213aa0c(u32 a);

void func_ov003_0213add0(u32 a, u32 b, u32 c)
{
    func_ov003_0213a978();
    data_021318a8 = 0;
    func_ov003_0213a920(b);
    func_ov003_0213aa0c(c);
}
