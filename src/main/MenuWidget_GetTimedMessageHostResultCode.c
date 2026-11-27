#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[3];
    s32 f80_0 : 1;
    u8 pad84[0x0];
    u8 f84;
    u8 pad85[3];
    u8 f88;
} O;
extern u8 gMenuWidgetTimedMessageResultCodes[][0x15];
u32 MenuWidget_GetTimedMessageHostResultCode(O *o)
{
    if (o == 0) return 0xc;
    if (o->state != 0) return 0xc;
    if (!o->f80_0) return 0xc;
    if (o->f88 >= 2) return 0xc;
    return gMenuWidgetTimedMessageResultCodes[o->f88][o->f84];
}
