#include "types.h"
extern u8 *data_ov004_0213e0c8;
extern void func_0205361c(void *p);
extern s32 func_020e8b6c(void);
extern void func_02101f00(u8 *p, u32 a);
extern void func_0210221c(u8 *p, u32 a, u32 b);
extern void func_021025a8(u8 *p, u32 a, u32 b);
extern void func_0201f188(u8 *p);
#pragma opt_strength_reduction off
void func_ov004_02133e24(void) {
    s32 i = 0;
    goto cond;
body:
    func_0205361c(data_ov004_0213e0c8 + 0x98 + i * 4);
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
    if (*(s32 *)(data_ov004_0213e0c8 + 0xb0) != -1) {
        func_0205361c(data_ov004_0213e0c8 + 0xb0);
    }
    func_02101f00(data_ov004_0213e0c8, 1);
    func_0210221c(data_ov004_0213e0c8 + 0x24, 0, 1);
    func_021025a8(data_ov004_0213e0c8 + 0x48, 0, 1);
    func_021025a8(data_ov004_0213e0c8 + 0x70, 2, 1);
    func_0201f188(data_ov004_0213e0c8);
    data_ov004_0213e0c8 = 0;
}
