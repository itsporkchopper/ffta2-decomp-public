#include "types.h"
extern u32 func_020e3424(u8 *);
extern void *func_020b1888(void *, s32);
extern void func_020afc78(void *, s32, u32);
void func_020e3468(u8 *o) {
    *(u32 *)(o + 0xc0) = func_020e3424(o);
    func_020afc78(func_020b1888(o + 0x24, 15), 0, *(u32 *)(o + 0xc0));
}
