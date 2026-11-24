#include "types.h"

typedef struct {
    u8 pad[0x10];
    u32 f10;
} T;

extern T gPowerManagementState;
extern u32 func_0200e414(u32);
extern u32 func_0200e3c0(u32, u32, u32);

u32 func_0200e86c(u32 a, u32 b, u32 c, u32 d)
{
    if (a != 0) {
        if (a == 1) {
            if (c == 0) {
                if (*(u32 *)0x27ffc3c - gPowerManagementState.f10 <= 7) {
                    return 0;
                }
            }
            if (b != 0) {
                if (d != 0) {
                    func_0200e414(b);
                } else {
                    func_0200e3c0(b, 0, 0);
                }
            }
            *(vu16 *)0x4000304 |= 1;
        }
    } else {
        *(vu16 *)0x4000304 &= ~1;
        gPowerManagementState.f10 = *(u32 *)0x27ffc3c;
        if (b != 0) {
            if (d != 0) {
                func_0200e414(b);
            } else {
                func_0200e3c0(b, 0, 0);
            }
        }
    }
    return 1;
}
