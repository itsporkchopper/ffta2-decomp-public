#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 pad8[0x14];
    u8 f1c[0x10];
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u32 f30;
    u8 pad34[8];
    u8 f3c;
    u8 f3d;
    s16 f3e;
    u8 f40;
    u8 f41;
} Ch;

extern u8 gNnsSequencePriorityList[];
extern const s16 SNDi_DecibelTable[];
extern u32 SND_GetPlayerStatus(void);
extern Ch *NNS_FndGetNextListObject(void *list, Ch *prev);
extern u32 SND_IsFinishedCommandTag(u32 a);
extern void NnsSeqPlayer_ReleaseState(Ch *c);
extern void NNSi_SndFaderUpdate(void *p);
extern s32 NNSi_SndFaderGet(void *p);
extern void SND_SetPlayerVolume(u32 a, s32 b);
extern u32 NNSi_SndFaderIsFinished(void *p);
extern void NnsSeqPlayer_ForceStopSequence(Ch *c);
extern void SND_StartPreparedSeq(u32 a);

void NNSi_SndPlayerMain(void)
{
    u32 mask;
    Ch *c;
    Ch *next;
    s32 v;
    s32 lim = -0x8000;

    mask = SND_GetPlayerStatus();
    c = NNS_FndGetNextListObject(gNnsSequencePriorityList, 0);
    if (c == 0) {
        return;
    }
    do {
        next = NNS_FndGetNextListObject(gNnsSequencePriorityList, c);
        if (c->f2d == 0) {
            if (SND_IsFinishedCommandTag(c->f30) != 0) {
                c->f2d = 1;
            }
        }
        if (c->f2d != 0 && !(mask & (1 << c->f3c))) {
            NnsSeqPlayer_ReleaseState(c);
        } else {
            s32 b, d, a, e;
            NNSi_SndFaderUpdate(c->f1c);
            b = SNDi_DecibelTable[c->f41];
            d = SNDi_DecibelTable[c->f40];
            a = SNDi_DecibelTable[c->f4[0x20]];
            e = NNSi_SndFaderGet(c->f1c);
            v = SNDi_DecibelTable[e >> 8] + (a + (d + b));
            if (v < lim) {
                v = lim;
            } else if (v > 0x7fff) {
                v = 0x7fff;
            }
            if (v != c->f3e) {
                SND_SetPlayerVolume(c->f3c, v);
                c->f3e = v;
            }
            if (c->f2c == 2) {
                if (NNSi_SndFaderIsFinished(c->f1c) != 0) {
                    NnsSeqPlayer_ForceStopSequence(c);
                }
            }
            if (c->f2f != 0) {
                SND_StartPreparedSeq(c->f3c);
                c->f2f = 0;
            }
        }
        c = next;
    } while (next != 0);
}
