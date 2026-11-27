#include "types.h"

extern s32 func_0210d03c(s32 a, void *b, void *c, s32 d, s32 e);

s32 SaveMenu_ReadDirectoryBlocks(s32 a, void *b, void *c)
{
    return func_0210d03c(a, c, b, 0x1b8, 0);
}
