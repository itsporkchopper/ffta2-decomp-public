#include "types.h"

extern void func_02029d4c(void *p, s32 a);
extern void func_02028c70(void *self, s32 a);

typedef struct { u8 pad[0xf4]; u16 h; } S;

void func_02028c40(S *self)
{
    func_02029d4c((u8 *)self + 0xfc, self->h);
    func_02029d4c((u8 *)self + 0x148, self->h);
    func_02028c70(self, 0);
}
