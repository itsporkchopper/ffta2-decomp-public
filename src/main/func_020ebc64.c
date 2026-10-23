#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G data_021318ec;
extern char data_02131a7c[], data_02131a58[], data_02131a30[], data_02131a08[], data_021319e4[], data_021319bc[];
extern void func_02101f00(void *, s32);
extern void func_0210221c(void *, s32, s32);
extern void func_021025a8(void *, s32, s32);
extern void func_02101ea8(void *, s32);
extern void func_02102954(void *, s32);
void func_020ebc64(void)
{
    if (data_021318ec.f14 == 0) return;
    func_02101f00(data_02131a7c, 0);
    func_0210221c(data_02131a58, 0, 0);
    func_021025a8(data_02131a30, 0, 0);
    func_021025a8(data_02131a08, 2, 0);
    func_02101ea8(data_021319e4, 0);
    func_02102954(data_021319bc, 0);
    data_021318ec.f14 = 0;
}
