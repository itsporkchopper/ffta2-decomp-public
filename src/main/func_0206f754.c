#include "types.h"
extern u8 *func_020672ec(void);
extern struct { u32 pad; u8 f4; u8 pad2[7]; u32 n; } data_02129a74;
extern void func_02057ca8(void *a, void *b, s32 c);
extern void func_02057b14(void *a, void *b, s32 c, s32 d);
extern void func_020579dc(void *a, void *b, s32 c, s32 d);
extern void func_0203dc44(void *p);
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
void func_0206f754(M *m)
{
    func_02057ca8(func_020672ec() + 0x9db8, m, 1);
    func_02057b14(func_020672ec() + 0x9db8, m, (*(s32 **)(func_020672ec() + 0xc454))[2], 1);
    if (data_02129a74.f4 & 2) {
        func_020579dc(func_020672ec() + 0x9db8, m, (*(s32 **)(func_020672ec() + 0xc454))[2], 1);
    }
    func_0203dc44(func_020672ec() + 0x3dec);
    m->cb(4);
    data_02129a74.n = 1;
}
