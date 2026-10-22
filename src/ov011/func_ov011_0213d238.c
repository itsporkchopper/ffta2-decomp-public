#include "types.h"

typedef struct {
    u8 pad0[0x1fe];
    u16 h1fe;
    u8 pad200[0x21c - 0x200];
    u32 w21c;
} Self;

extern void func_ov011_02134aec(void);
extern void func_ov011_021346bc(void *, s32);
extern void func_ov011_0213bd20(void *);

s32 func_ov011_0213d238(Self *self) {
    func_ov011_02134aec();
    self->w21c &= ~0x200;
    {
        u32 v = 0x10;
        self->h1fe = v;
        func_ov011_021346bc(self, v << 4);
    }
    func_ov011_0213bd20(self);
    return 0;
}
