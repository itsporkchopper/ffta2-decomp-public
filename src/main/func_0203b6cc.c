#include "types.h"
typedef struct { u8 pad[0x21a]; s16 f21a; } S;
extern s32 func_0203aab4(S *);
s32 func_0203b6cc(S *s)
{
    s->f21a--;
    if (s->f21a > 0) {
        return 1;
    }
    s->f21a = 0;
    return func_0203aab4(s);
}
