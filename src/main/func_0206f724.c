#include "types.h"
extern struct { u32 pad[3]; u32 n; } data_02129a74;
extern u32 func_0201db30(s32 a, void *b, s32 c, s32 d);
extern void func_0206f754(void);
void func_0206f724(void)
{
    data_02129a74.n = 0;
    func_0201db30(5, func_0206f754, 0x2000, 0xa9);
}
