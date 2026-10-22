#include "types.h"
extern struct { u32 f0; u32 (*f4)(void); } data_02121380;
extern void func_020106c0(void);
extern void func_02008e98(void);
void func_0201065c(u32 a, u32 b) {
    u32 r;
    u32 t = b & 0x3f;
    if (t == 0x11) {
        r = data_02121380.f0;
        if (r != 0) return;
        r = 1;
        data_02121380.f0 = r;
        if (data_02121380.f4 != 0) {
            r = data_02121380.f4();
        }
        if (r == 0) return;
        func_020106c0();
    } else {
        func_02008e98();
    }
}
