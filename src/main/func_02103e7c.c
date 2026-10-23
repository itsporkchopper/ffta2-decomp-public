#include "types.h"
extern s32 data_02132208;
extern u16 data_02132244[];
extern u8 data_0213221c[];
extern s32 func_020978fc(void);
extern void func_02009650(void *dst, void *src, s32 n);
extern void func_020835a4(s32 a, s32 b, void *c, s32 d);
extern char abs_000001a2[];
void func_02103e7c(void)
{
    if (func_020978fc() == 0) return;
    data_02132208--;
    if (data_02132208 == -1) data_02132208 = 0x59;
    func_02009650(&data_02132244[data_02132208 / 6], data_0213221c, 0x1e);
    func_020835a4(0x1f, 0x1a2, data_0213221c, 0x1e);
}
