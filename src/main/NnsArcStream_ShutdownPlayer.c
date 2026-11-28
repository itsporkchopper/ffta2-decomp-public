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
extern u8 gNnsArchiveStreamThreadCommandList[];
extern void NnsArcStream_ReleaseChannels(S *o);
extern void NnsArcStream_RemovePlayerCommands(void *a, S *o);
extern void NnsArcStream_ReleasePlayer(S *o);

void NnsArcStream_ShutdownPlayer(S *o)
{
    u8 *g;
    if (!o->f0) {
        return;
    }
    NnsArcStream_ReleaseChannels(o);
    o->fn168(o);
    NnsArcStream_RemovePlayerCommands(gNnsArchiveStreamThreadCommandList, o);
    g = gNnsArchiveStreamPrepareThreadLookupBase.p;
    if (g != 0) {
        NnsArcStream_RemovePlayerCommands(g + 0x4e0, o);
    }
    NnsArcStream_ReleasePlayer(o);
}
