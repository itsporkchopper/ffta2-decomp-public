#include "types.h"

typedef char *va_list;
#define va_start(ap, p) ((ap) = (va_list)(((u32)&(p)) & ~3) + 4)
#define va_arg(ap, t) (*(t *)(((ap) += 4) - 4))

extern u16 *func_ov013_02136048(void);
extern void func_02007b60(void *p, u32 n);
extern s32 func_0200ac9c(s32 a, void *b, s32 c);
extern void func_02007788(void *a, void *b, s32 c);
extern u8 data_ov013_0213f5c8[];

s32 func_ov013_021360a0(u16 id, u16 n, ...)
{
    va_list ap;
    u16 *p;
    s32 i;
    s32 r;
    p = func_ov013_02136048();
    if (p == 0) return 8;
    p[0] = id;
    va_start(ap, n);
    for (i = 0; i < n; i++) {
        ((u32 *)p)[i + 1] = va_arg(ap, u32);
    }
    func_02007b60(p, 0x100);
    r = func_0200ac9c(10, p, 0);
    func_02007788(data_ov013_0213f5c8, p, 1);
    if (r < 0) return 8;
    return 2;
}
