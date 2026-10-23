#include "types.h"
typedef struct { u8 pad[0x478]; u32 f478; u8 pad2[0x1d]; u8 f499; } G;
extern G *data_0212eec8;
void func_02091738(u32 v)
{
    if (data_0212eec8 != 0) data_0212eec8->f478 = v;
}
