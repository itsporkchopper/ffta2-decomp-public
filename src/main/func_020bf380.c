#include "types.h"

typedef struct {
    u8 pad0[0x84];
    u32 f84;
    u8 pad1[0x5b4 - 0x88];
    u32 f5b4;
    u32 f5b8;
    u8 pad2[0x7e0 - 0x5bc];
    u32 lo : 8;
    u32 flag : 1;
    u32 mid : 7;
    u32 f7e0b : 16;
} S;

extern void func_02053924(u32 a);
extern void func_02084d38(s32 a);
extern void func_020a2ae8(s32 a);
extern void func_020e0b90(s32 a);
extern void func_020e10c8(void);

s32 func_020bf380(S *s)
{
    if (((*(u32 *)((u8 *)s + 0x7e0) << 17) >> 25) == 0) {
        func_02053924(s->f84);
        func_02084d38(0x2f);
        func_02084d38(0x1e);
        func_02084d38(0x1f);
        *(u32 *)((u8 *)s + 0x7e0) |= 0x10000000;
        s->f5b8 = 0;
        s->f5b4 = 0x10000007;
        func_020a2ae8(1);
        func_020e0b90(0x10);
        func_020e0b90(0x20);
        func_020e10c8();
    } else {
        return 0;
    }
    return 1;
}
