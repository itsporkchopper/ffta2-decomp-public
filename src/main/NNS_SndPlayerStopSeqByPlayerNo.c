#include "types.h"

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x24];
    u8 f2c;
    u8 pad2d[0x17];
} Ch;

typedef struct {
    u8 pad[0x24];
} E;

extern E data_02124224[];
extern Ch gNnsSequencePlayers[];
extern void NNSi_SndPlayerStopSeq(Ch *c, u32 v);

void NNS_SndPlayerStopSeqByPlayerNo(u32 idx, u32 v)
{
    s32 i;
    Ch *c;
    E *e = &data_02124224[idx];
    c = gNnsSequencePlayers;
    for (i = 0; i < 16; i++, c++) {
        if (c->f2c != 0 && c->f4 == e) {
            NNSi_SndPlayerStopSeq(c, v);
        }
    }
}
