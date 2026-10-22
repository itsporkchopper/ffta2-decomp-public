#include "types.h"

extern s32 func_02029ee4(void *a, void *b, void *c, s32 d);

typedef struct { u8 pad[0xe0]; u8 *p; } S;

s32 func_0202985c(S *self, s32 msg)
{
    return func_02029ee4(self->p + 0x130, self, (u8 *)self + 0x148, msg);
}
