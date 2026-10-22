#include "types.h"

typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;

extern s32 func_ov014_02132fc0(Self *self);
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern u32 func_020ca3f8(u8 *a, u8 *b);
extern void func_0201e80c(Self *self, s32 *h, s32 v);

void func_ov014_02133084(Self *self)
{
    s32 h;
    u8 a;
    u8 b;
    u32 k;
    h = func_ov014_02132fc0(self);
    for (;;) {
        k = func_0201ead8();
        if (func_020ca450() & 2) {
            if (func_020ca3f8(&a, &b) != 0) k = 1;
        }
        if (k & 3) break;
        self->cb(1);
    }
    func_0201e80c(self, &h, 0);
}
