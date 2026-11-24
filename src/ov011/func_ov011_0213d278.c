#include "types.h"

typedef struct {
    u8 pad0[0x1fe];
    u16 h1fe;
} Self;

extern void func_ov011_02134aec(void);
extern void func_ov011_021346bc(void *, s32);
extern void func_ov011_02136648(void *);
extern u32 *UiElement_FindById(void *, s32);

s32 func_ov011_0213d278(Self *self) {
    u32 *p;
    func_ov011_02134aec();
    self->h1fe = 0x49;
    func_ov011_021346bc(self, self->h1fe << 3);
    p = UiElement_FindById((u8 *)self + 0x24, 0xd);
    p[2] |= 0x40000000;
    func_ov011_02136648(self);
    return 0;
}
