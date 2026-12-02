#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; u8 pad2[0x18]; s32 f40; } S;
typedef struct {
    void *head;
    void *tail;
    u16 count;
    u16 linkOffset;
} NnsSoundList;

typedef char NnsSoundListSize[(sizeof(NnsSoundList) == 0xc) ? 1 : -1];

NnsSoundList gNnsStreamList;
extern void NNS_SndFreeAlarm(s32 n);
extern void NNS_FndRemoveListObject(void *list, void *obj);
void NnsStream_ReleaseState(S *s)
{
    NNS_SndFreeAlarm(s->f40);
    NNS_FndRemoveListObject(&gNnsStreamList, s);
    s->f24_0 = 0;
}
