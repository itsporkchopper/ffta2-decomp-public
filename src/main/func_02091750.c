#include "types.h"
typedef struct { u8 pad[0x478]; u32 f478; u8 pad2[0x1d]; u8 f499; } G;
extern G *data_0212eec8;
u32 func_02091750(void)
{
    if (data_0212eec8 != 0) return data_0212eec8->f478;
    return 0;
}
