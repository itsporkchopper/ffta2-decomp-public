#include "types.h"
typedef struct { u8 pad[8]; u8 f8; } Q;
typedef struct { u8 pad[0x108]; Q *q; } G;
extern G *data_0212eea8;
extern BOOL func_02090f08();
u8 func_02090f60(void)
{
    if (func_02090f08() == 0) return 0;
    return data_0212eea8->q->f8;
}
