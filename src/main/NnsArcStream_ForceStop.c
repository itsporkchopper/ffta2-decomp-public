#include "types.h"

typedef struct S {
    u8 pad0[0xe8];
    u8 sub[0x28];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 w114;
    s32 w118;
    u32 w11c;
    s32 w120;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 w154;
    s32 w158;
    s32 w15c;
    u8 pad160[8];
    void (*fn168)(struct S *);
    u32 w16c;
    void (*fn170)(struct S *);
} S;


extern struct { u32 w0; u8 *p; } gNnsArchiveStreamPrepareThreadLookupBase;
extern u8 gNnsArchiveStreamThreadMutex[];
extern void OS_LockMutex(void *a);
extern void OS_UnlockMutex(void *a);
extern void NNS_SndStrmStop(S *o);
extern void NnsArcStream_ShutdownPlayer(S *o);

void NnsArcStream_ForceStop(S *o)
{
    u8 *g;
    OS_LockMutex(gNnsArchiveStreamThreadMutex);
    g = gNnsArchiveStreamPrepareThreadLookupBase.p;
    if (g != 0) {
        OS_LockMutex(g + 0x4c8);
    }
    if (o->f1) {
        NNS_SndStrmStop(o);
    }
    if (o->f0) {
        o->fn170(o);
    }
    NnsArcStream_ShutdownPlayer(o);
    OS_UnlockMutex(gNnsArchiveStreamThreadMutex);
    g = gNnsArchiveStreamPrepareThreadLookupBase.p;
    if (g != 0) {
        OS_UnlockMutex(g + 0x4c8);
    }
}
