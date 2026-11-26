#include "types.h"

extern u32 data_021318a8;
extern void AuctionSub_CountSavedVariableValues(s32);
extern u32 func_020d3a5c(void);
extern void func_ov005_021360e0(s32);
extern void func_ov005_02135dac(s32);
extern void func_ov005_02135f68(s32);

void func_ov005_021361b4(s32 a)
{
    AuctionSub_CountSavedVariableValues(a);
    data_021318a8 = 0;
    if (func_020d3a5c() == 0x172 && (a == 2 || a == 5)) {
        func_ov005_021360e0(a);
        return;
    }
    func_ov005_02135dac(a);
    func_ov005_02135f68(a);
}
