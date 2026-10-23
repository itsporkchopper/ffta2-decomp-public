#include "types.h"
typedef struct {
    u8 pad[0xbc];
    s32 fbc;
} O;
extern O *func_020e33d8(s32 a);
BOOL func_020e6474(s32 a)
{
    O *o = func_020e33d8(a);
    if (o == 0) {
        return 1;
    }
    return o->fbc <= 0;
}
