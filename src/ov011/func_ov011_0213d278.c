#include "types.h"

typedef struct {
    u8 pad0[0x24];
    u8 x24[0xda];
    u16 h1fe;
} Self;

extern void func_ov011_02134aec(void);
extern void func_ov011_021346bc(void *, s32);
extern void func_ov011_02136648(void *);
extern u32 *func_020b1888(void *, s32);

s32 func_ov011_0213d278(Self *self) {
    u32 *p;
    func_ov011_02134aec();
    {
        u32 v = 0x49;
        self->h1fe = v;
        func_ov011_021346bc(self, v << 3);
    }
    p = func_020b1888(self->x24, 0xd);
    p[2] |= 0x40000000;
    func_ov011_02136648(self);
    return 0;
}
