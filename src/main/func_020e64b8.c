#include "types.h"
typedef struct {
    u8 pad[0x80];
    s32 f80;
} O;
extern O *func_020e33d8(s32 a);
s32 func_020e64b8(s32 a)
{
    O *o = func_020e33d8(a);
    if (o != 0) {
        return o->f80;
    }
    return 6;
}
