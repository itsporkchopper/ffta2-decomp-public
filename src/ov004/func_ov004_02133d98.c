#include "types.h"
extern u8 *data_ov004_0213e0c8;
extern void func_0205361c(void *p);
extern void func_020d0c50(u32 a);
extern u8 *func_020e89b4(void);
extern u8 *func_020e89a0(void);
extern BOOL func_020e8a70(u8 *p);
extern u32 func_ov004_02133bd8(u32 a, u32 b, u32 c);
void func_ov004_02133d98(s32 x) {
    u8 *r5;
    u8 *r4;
    u32 a;
    u32 b;
    if (x == 0) return;
    if (*(s32 *)(data_ov004_0213e0c8 + 0xb0) != -1) {
        func_0205361c(data_ov004_0213e0c8 + 0xb0);
    }
    func_020d0c50(0x16);
    r5 = func_020e89b4();
    r4 = func_020e89a0();
    if (func_020e8a70(r5) == 0) {
        a = x + 0xfa0;
        b = 1;
    } else {
        a = *(u16 *)(r4 + x * 2 + 0x2c) + 0x2f8 + 0x2800;
        b = 3;
    }
    *(u32 *)(data_ov004_0213e0c8 + 0xb0) = func_ov004_02133bd8(a, b, 3);
}
