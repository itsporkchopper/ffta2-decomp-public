#include "types.h"

extern struct { u8 pad[0x2c]; s32 f2c; u8 pad2[0xc]; s32 f3c; } gItemInfoState;
extern u8 data_02132778[], data_02132754[], data_02132704[], data_0213272c[];
extern void ItemInfo_ReleaseSharedGraphics(void);
extern void func_02101f00(void *, s32);
extern void func_0210221c(void *, s32, s32);
extern void func_021025a8(void *, s32, s32);
extern void func_021013f4(void);

void func_021128b4(void)
{
    ItemInfo_ReleaseSharedGraphics();
    func_02101f00(data_02132778, 0);
    func_0210221c(data_02132754, 0, 0);
    func_021025a8(data_02132704, 0, 0);
    func_021025a8(data_0213272c, 2, 0);
    func_021013f4();
    gItemInfoState.f2c = 1;
    gItemInfoState.f3c = 0;
}
