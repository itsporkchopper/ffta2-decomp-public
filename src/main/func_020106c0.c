#include "types.h"
extern void MI_StopDma(u32);
extern s32 func_0200e58c(void);
extern void OS_SpinWait(u32);
extern void func_020107ac(u32, u32);
extern void OS_Terminate(void);
void func_020106c0(void) {
    u32 f = 1;
    s32 r;
    MI_StopDma(0);
    MI_StopDma(f);
    MI_StopDma(2);
    MI_StopDma(3);
    if (((*(u16 *)0x27fffa8 & 0x8000) >> 15) != 0) {
        r = func_0200e58c();
        if (r == 4) {
            do {
                OS_SpinWait(0xa3a47);
                r = func_0200e58c();
            } while (r == 4);
        }
        if (r == 0) f = 0;
    }
    if (f != 0) {
        func_020107ac(1, 1);
    }
    OS_Terminate();
}
