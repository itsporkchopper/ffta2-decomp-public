#include "types.h"
typedef struct { u8 pad[0x47c]; u16 f; } G;
extern G *data_0212eec8;
void func_02091324(u16 v)
{
    if (data_0212eec8 != 0) data_0212eec8->f = v;
}
