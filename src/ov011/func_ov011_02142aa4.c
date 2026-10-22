#include "types.h"

typedef struct {
    void *p0;
    u8 pad4[0x58 - 4];
    void *p58;
} Self;

extern u32 func_020b4e18(void *, s32);
extern void func_0204069c(void *, u32);

static inline BOOL fl(void *o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}

void func_ov011_02142aa4(Self *self) {
    if (self->p58 == 0) return;
    if (fl(self->p0, 0x200)) return;
    func_0204069c((u8 *)self + 4, 0x7fff);
}
