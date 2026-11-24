#include "types.h"
typedef struct { u32 pad[6]; s32 f18; s32 f1c; } S24;
extern u8 data_02130ed0[], data_02130eac[], data_02130e84[], data_02130e5c[], data_02130e34[];
extern S24 data_02130e10;
extern u8 data_02130dec[], data_02130dc8[], data_02130da0[], data_02130d78[];
extern void func_02101f00(void *, s32);
extern void func_0210221c(void *, s32, s32);
extern void func_021025a8(void *, s32, s32);
extern void SubBgChar_FreeTiles(s32, u32);
extern void Mem_FreeThunk(s32);
extern void func_02101ea8(void *, s32);
extern void func_02102954(void *, s32);
extern void func_020a9250(void);
void func_020a968c(void)
{
    s32 v;
    func_02101f00(data_02130ed0, 1);
    func_0210221c(data_02130eac, 0, 1);
    func_021025a8(data_02130e84, 0, 1);
    func_021025a8(data_02130e5c, 0, 1);
    func_021025a8(data_02130e34, 0, 1);
    v = data_02130e10.f1c;
    if (v != -1) {
        SubBgChar_FreeTiles(1, (u16)v);
        data_02130e10.f1c = -1;
    }
    if (data_02130e10.f18 != 0) {
        Mem_FreeThunk(data_02130e10.f18);
        data_02130e10.f18 = 0;
    }
    func_02101ea8(data_02130dec, 1);
    func_02101ea8(data_02130dc8, 1);
    func_02102954(data_02130da0, 1);
    func_02102954(data_02130d78, 1);
    func_020a9250();
}
