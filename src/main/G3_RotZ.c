#include "types.h"

void G3_RotZ(s32 sineFx12, s32 cosineFx12)
{
    vu32 *r = (vu32 *)0x4000468;
    *r = cosineFx12;
    *r = sineFx12;
    *r = 0;
    *r = -sineFx12;
    *r = cosineFx12;
    *r = 0;
    *r = 0;
    *r = 0;
    *r = 0x1000;
}
