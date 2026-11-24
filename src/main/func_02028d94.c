#include "types.h"

extern s32 func_0202ac50(void *a, void *b, void *c, s32 d);

typedef struct { u8 pad[0xe0]; u8 *resource; } S;

s32 func_02028d94(S *transform, s32 matrixOut)
{
    return func_0202ac50(transform->resource + 0x140, transform, (u8 *)transform + 0x148, matrixOut);
}
