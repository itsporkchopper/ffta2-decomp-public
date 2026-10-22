#include "types.h"

extern u16 *func_ov013_02136048(void);
extern void func_02009650(void *src, void *dst, u32 n);
extern void func_02007b60(void *p, u32 n);
extern s32 func_0200ac9c(s32 a, void *b, s32 c);
extern void func_02007788(void *a, void *b, s32 c);
extern u8 data_ov013_0213f5c8[];

s32 func_ov013_0213614c(void *src, u32 n)
{
    u16 *p;
    s32 r;
    p = func_ov013_02136048();
    if (p == 0) return 8;
    func_02009650(src, p, n);
    func_02007b60(p, n);
    r = func_0200ac9c(10, p, 0);
    func_02007788(data_ov013_0213f5c8, p, 1);
    if (r < 0) return 8;
    return 2;
}
