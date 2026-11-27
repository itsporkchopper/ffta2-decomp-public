#include "types.h"

u32 Text_GetLineListBufferSize(u32 n)
{
    return (n - 1) * 0x38 + 0x44;
}
