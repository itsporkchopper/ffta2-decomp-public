#include "types.h"
extern struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    s32 (*f10)(u32, u32, u32, u32);
    u32 f14;
} data_02131bd4;
extern void func_020a2b0c(void);
BOOL func_020f8d00(void)
{
    u32 n, m;
    s32 r;
    s32 (*cb)(u32, u32, u32, u32) = data_02131bd4.f10;
    if (cb != 0) {
        n = data_02131bd4.f0;
        data_02131bd4.f0 = n + 1;
        if (n % 15 == 0) {
            m = data_02131bd4.f4 + 1;
            data_02131bd4.f4 = m;
            if (m == data_02131bd4.fc) {
                r = cb(data_02131bd4.f14, (data_02131bd4.f8 + data_02131bd4.fc)[-1], 0, data_02131bd4.fc - 1);
                if (r > 0) func_020a2b0c();
                return 0;
            }
            r = cb(data_02131bd4.f14, (data_02131bd4.f8 + m)[-1], data_02131bd4.f8[m], m - 1);
            if (r > 0) func_020a2b0c();
        }
        goto ret1;
    }
    return 0;
ret1:
    return 1;
}
