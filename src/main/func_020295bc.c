#include "types.h"

extern void *Curve_EvaluateChannel(void *p, s32 a);
extern void func_02029d4c(void *p, s32 a);
extern void func_02029610(void *self, s32 a);

typedef struct { u8 pad[0x1e5]; u8 b0 : 1; u8 b1 : 1; } M;
typedef struct { u8 pad0[0xe0]; M *m; u8 pad1[0x10]; u16 h; u8 pad2[0x9e]; void *r194; } S;

void func_020295bc(S *self)
{
    M *m = self->m;
    if (m->b1) {
        self->r194 = Curve_EvaluateChannel((u8 *)m + 0x1d4, 0);
    }
    func_02029d4c((u8 *)self + 0xfc, self->h);
    func_02029d4c((u8 *)self + 0x148, self->h);
    func_02029610(self, 0);
}
