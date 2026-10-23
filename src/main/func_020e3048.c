#include "types.h"
extern void func_020e2e28(void *);
extern void func_020b25c8(void *);
typedef struct { u8 pad0[0x78]; u32 f78; u8 pad1[0x2c]; u32 lo : 8; s32 f : 1; u32 hi : 23; } X;
void func_020e3048(X *o) {
    u32 v = *(u32 *)((u8 *)o + 0xa8);
    if (o->f == 0) {
        *(u32 *)((u8 *)o + 0xa8) = v | 0x80;
    } else {
        func_020e2e28(o);
    }
    if (o != 0) o->f78 &= ~0x80;
    func_020b25c8(o);
}
