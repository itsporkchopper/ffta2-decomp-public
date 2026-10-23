#include "types.h"
typedef struct { s32 a; u8 b; u8 pad; u16 h; } L;
extern void func_02009594(void *d, u32 v, u32 n);
extern s32 func_02087060(L *l);
extern void func_02087b14(void);
extern void func_02087b3c(void);
s32 func_0209e024(u8 *self, u8 *p) {
    L l;
    func_02009594(&l, 0, 8);
    if (p[2] == 0) {
        l.a = 1;
        l.b = 0x64;
    } else {
        l.a = 0;
        l.b = 0;
    }
    l.h = p[3];
    if (func_02087060(&l) == 0) return 0x10;
    *(void **)(self + 0x1c) = (void *)func_02087b14;
    if (p[2] != 0) *(void **)(self + 8) = (void *)func_02087b3c;
    return 0x15;
}
