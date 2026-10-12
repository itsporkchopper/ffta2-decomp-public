#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern s8 data_0213143c;
extern s8 data_0213143d;
extern s8 data_0213143e;
extern s8 data_0213143f;
extern void func_ov003_02133760(s32 a);
extern void func_ov003_021337b4(void);
extern void func_ov003_02133630(u32 a);
extern void func_ov003_0213366c(u32 a);
extern void func_ov003_02133740(u32 a);
extern s32 func_ov003_021332ec(u32 a);
extern s32 func_ov003_02132fe8(u32 a);
extern void func_02112d28(u32 a);
extern void func_0201eb08(void);

void func_ov003_02133824(u32 a)
{
    func_ov003_02133760(0);
    func_ov003_021337b4();
    *(u32 *)(*(u8 **)(data_ov003_0213f0a0 + 0x1bc) + 0x50) = 0;
    func_ov003_02133630(0);
    if (*(s8 *)(data_ov003_0213f0a0 + 0x8393) != 0) {
        func_ov003_0213366c(0);
    }
    if (*(s8 *)(data_ov003_0213f0a0 + 0x8390) != 0) {
        func_ov003_02133740(0);
    }
    while (1) {
        s32 r;
        if (data_0213143d <= 0) {
            r = func_ov003_021332ec(a);
            if (r == 0) {
                break;
            }
            if (r != 1) {
                continue;
            }
        }
        while (1) {
            r = func_ov003_02132fe8(a);
            if (r == 0) {
                break;
            }
            if (r != 1) {
                continue;
            }
            func_02112d28(a);
        }
    }
    data_0213143c = 0;
    data_0213143f = 0;
    data_0213143e = 0;
    data_0213143d = 0;
    *(s16 *)(data_ov003_0213f0a0 + 0x104) = -1;
    *(s16 *)(data_ov003_0213f0a0 + 0x10a) = -1;
    func_ov003_02133630(1);
    *(u32 *)(*(u8 **)(data_ov003_0213f0a0 + 0x1bc) + 0x50) = 1;
    if (*(s8 *)(data_ov003_0213f0a0 + 0x8393) != 0) {
        func_ov003_0213366c(1);
    }
    if (*(s8 *)(data_ov003_0213f0a0 + 0x8390) != 0) {
        func_ov003_02133740(1);
    }
    func_0201eb08();
}
