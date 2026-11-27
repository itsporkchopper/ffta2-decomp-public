#include "types.h"
typedef struct { u8 p[0x63]; u8 b63; } C;
extern C *func_020cb288(u32 id);
u32 MenuWidget_GetEntryInitialDayCountdown(u32 id)
{
    C *c = func_020cb288(id);
    if (c != 0) return c->b63;
    return 0;
}
