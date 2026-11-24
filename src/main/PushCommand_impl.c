#include "types.h"
extern u32 *SND_AllocCommand(u32);
extern void SND_PushCommand(u32 *);
void PushCommand_impl(u32 a, u32 b, u32 c, u32 d, u32 e) {
    u32 *p = SND_AllocCommand(1);
    if (p == 0) return;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    p[5] = e;
    SND_PushCommand(p);
}
