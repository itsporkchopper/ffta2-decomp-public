#include "types.h"
typedef struct { u8 pad[0x28]; u8 *buf; } F;
extern void func_02009650(void *, void *, u32);
u32 func_0200ba20(F *f, u32 a, u32 off, u32 n) {
    func_02009650(f->buf + off, (void *)a, n);
    return 0;
}
