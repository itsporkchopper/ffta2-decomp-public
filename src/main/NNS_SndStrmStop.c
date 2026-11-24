#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; } S;
extern void NnsStream_ForceStop(S *s);
void NNS_SndStrmStop(S *s)
{
    if (!s->f24_0) return;
    NnsStream_ForceStop(s);
}
