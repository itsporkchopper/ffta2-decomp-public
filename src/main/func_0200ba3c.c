#include "types.h"
typedef struct { u8 pad[0x28]; u8 *buf; } F;
extern void func_02009650(void *, void *, u32);
u32 func_0200ba3c(F *f, void *dst, u32 off, u32 n) {
    func_02009650(dst, f->buf + off, n);
    return 0;
}
