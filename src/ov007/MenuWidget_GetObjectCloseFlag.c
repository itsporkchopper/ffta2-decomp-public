#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
} S;

s32 MenuWidget_GetObjectCloseFlag(S *s)
{
    if (s != 0) {
        return s->b3;
    }
    return 1;
}
