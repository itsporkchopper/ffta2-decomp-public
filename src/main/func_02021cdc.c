#include "types.h"

extern u32 func_02021668(u32, void *, u32, u32);

u32 func_02021cdc(u32 a, ...)
{
    return func_02021668(1, &a, 1, 2);
}
