#include "types.h"

extern s32 func_0202ac50(void *a, void *b, void *c, s32 d);

typedef struct { u8 pad[0xe0]; u8 *p; } S;

s32 func_02028d94(S *self, s32 msg)
{
    return func_0202ac50(self->p + 0x140, self, (u8 *)self + 0x148, msg);
}
