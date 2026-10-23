#include "types.h"
extern struct { u8 pad[0x50]; s32 f50; } data_0211d2ac;
extern void func_02061474(s32 *, s32);
extern s32 func_020acea4(s32);
void func_020acfdc(void) {
    s32 v;
    func_02061474(&v, 1);
    data_0211d2ac.f50 = 0;
    func_020acea4(v);
    data_0211d2ac.f50 = 1;
}
