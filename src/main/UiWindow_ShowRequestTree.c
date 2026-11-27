#include "types.h"
extern void func_020e2e28(void *);
extern void UiObj_ShowTree(void *);
typedef struct { u8 pad0[0x78]; u32 f78; u8 pad1[0x2c]; u32 fa8; } X;
void UiWindow_ShowRequestTree(X *o) {
    u32 v = o->fa8;
    if (((s32)(v << 23) >> 31) == 0) {
        o->fa8 |= 0x80;
    } else {
        func_020e2e28(o);
    }
    if (o != 0) o->f78 &= ~0x80;
    UiObj_ShowTree(o);
}
