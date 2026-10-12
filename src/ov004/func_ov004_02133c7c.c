#include "types.h"
extern u8 *data_ov004_0213e0c8;
extern u8 data_021318e4[];
extern void func_02101da8(u8 *p);
extern void func_0210206c(u8 *p, u32 a);
extern void func_021023e4(u8 *p, u32 a);
extern BOOL func_02101e54(u8 *p);
extern BOOL func_0210219c(u8 *p);
extern BOOL func_02102514(u8 *p);
extern s32 func_020e8b6c(void);
extern u32 func_ov004_02133bd8(u32 a, u32 b, u32 c);
#pragma opt_strength_reduction off
void func_ov004_02133c7c(u8 *a) {
    s32 i;
    func_02101da8(data_ov004_0213e0c8);
    func_0210206c(data_ov004_0213e0c8 + 0x24, 0);
    func_021023e4(data_ov004_0213e0c8 + 0x48, 0);
    func_021023e4(data_ov004_0213e0c8 + 0x70, 2);
    for (;;) {
        if (func_02101e54(data_ov004_0213e0c8) != 0
            && func_0210219c(data_ov004_0213e0c8 + 0x24) != 0
            && func_02102514(data_ov004_0213e0c8 + 0x48) != 0
            && func_02102514(data_ov004_0213e0c8 + 0x70) != 0) {
            break;
        }
        (*(void (**)(u32))(a + 0xc))(1);
    }
    i = 0;
    goto cond;
body:
    {
        u32 c = data_021318e4[i];
        u32 x = (c == 0x20) ? 0x32e8 : c + 0x32c8;
        *(u32 *)(data_ov004_0213e0c8 + 0x98 + i * 4) = func_ov004_02133bd8(x, 2, i * 2 + 10);
    }
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
