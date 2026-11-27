#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[8];
    u8 f85;
} O;
extern u32 MenuWidget_GetTimedMessageHostResultCode(O *);
s32 MenuWidget_ReadTimedMessageHostResult(O *o, u8 *out)
{
    if (o->state != 0) return 0;
    if (o->f85 != 0) {
        if (out != 0) {
            out[0] = o->f85;
            out[1] = MenuWidget_GetTimedMessageHostResultCode(o);
        }
        return 1;
    }
    return 0;
}
