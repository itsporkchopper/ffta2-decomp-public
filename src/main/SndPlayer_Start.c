#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

extern void NNS_SndArcSetCurrent(void);
extern s32 NNS_SndArcGetSeqCount(void);
extern void NNS_SndArcPlayerStartSeq(void *, u32);
extern s32 SndPlayer_SelectSequencePlayer(S *, u32);
extern void NNS_SndArcPlayerStartSeqArcEx(void *, s32, s32, s32, u32, u32);
extern void NNS_SndPlayerSetVolume(void *, s32);

void SndPlayer_Start(S *s, u32 b)
{
    NNS_SndArcSetCurrent();
    if (s->f6 && NNS_SndArcGetSeqCount() != 0) {
        NNS_SndArcPlayerStartSeq(s->h94, b);
    } else {
        NNS_SndArcPlayerStartSeqArcEx(s->h94, SndPlayer_SelectSequencePlayer(s, b), -1, -1, 0, b);
    }
    NNS_SndPlayerSetVolume(s->h94, s->aa8 / 0x1000);
}
