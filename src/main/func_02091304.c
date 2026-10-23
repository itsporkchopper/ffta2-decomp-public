#include "types.h"
typedef struct { u8 pad[0x47c]; u16 f; } G;
extern G *data_0212eec8;
u32 func_02091304(void)
{
    if (data_0212eec8 != 0) return data_0212eec8->f;
    return 0;
}
