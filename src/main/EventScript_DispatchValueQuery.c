#include "types.h"

extern s32 (*const gEventScriptValueQueries[])();

s32 EventScript_DispatchValueQuery(s32 a, s32 b, s32 c, s32 d)
{
    s32 i;
    if (a < 0) i = 0;
    else {
        i = a;
        if (i > 0x23) i = 0x23;
    }
    return gEventScriptValueQueries[i](b, c, d);
}
