#include "types.h"
typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 pad7d[0xfc - 0x7d];
    s32 c0 : 1;
    s32 c1 : 1;
    s32 c2 : 1;
} O;
u32 MenuWidget_IsCompositeContentRefreshIdle(O *o)
{
    if (o == 0) return 0;
    if (o->f7c != 4) return 0;
    return o->c1 == 0;
}
