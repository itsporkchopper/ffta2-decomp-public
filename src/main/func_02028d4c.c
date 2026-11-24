#include "types.h"

extern s32 Curve_EvaluateAttachedPosition(void *a, void *b, void *c, s32 d);

typedef struct { u8 pad[0xe0]; u8 *p; } S;

s32 func_02028d4c(S *self, s32 msg)
{
    return Curve_EvaluateAttachedPosition(self->p + 0x140, self, (u8 *)self + 0x148, msg);
}
