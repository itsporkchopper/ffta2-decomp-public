#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; u8 pad2[0x18]; s32 f40; } S;
extern u8 gNnsStreamList[];
extern void NNS_SndFreeAlarm(s32 a);
extern void NNS_FndRemoveListObject(void *l, void *c);
void NnsStream_ReleaseState(S *s)
{
    NNS_SndFreeAlarm(s->f40);
    NNS_FndRemoveListObject(gNnsStreamList, s);
    s->f24_0 = 0;
}
