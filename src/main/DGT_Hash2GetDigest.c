#include "dgt_hash2.h"

extern void MIi_CpuClear32(u32, void *, u32);

void DGT_Hash2GetDigest(DgtHash2Context *hashContext, u8 *out)
{
    u32 *w = hashContext->messageBlock.words;
    s32 i;
    s32 n = hashContext->bufferedByteCount;
    u8 *b;
    u32 t;

    i = n >> 2;
    if ((n & 3) == 0) {
        w[i] = 0;
    }
    b = (u8 *)hashContext->messageBlock.words;
    b[n] = 0x80;
    n++;
    while (n & 3) {
        b[n] = 0;
        n++;
    }
    i++;
    if (hashContext->bufferedByteCount >= 0x38) {
        while (i < 16) {
            w[i] = 0;
            i++;
        }
        gDgtHash2ProcessorAndTestVectors.processBlocks(hashContext, w, 0x40);
        i = 0;
    }
    while (i < 14) {
        w[i] = 0;
        i++;
    }
    t = hashContext->bitCountLow;
    b[0x3f] = t;
    b[0x3e] = t >> 8;
    b[0x3d] = t >> 16;
    b[0x3c] = t >> 24;
    t = hashContext->bitCountHigh;
    b[0x3b] = t;
    b[0x3a] = t >> 8;
    b[0x39] = t >> 16;
    b[0x38] = t >> 24;
    gDgtHash2ProcessorAndTestVectors.processBlocks(hashContext, w, 0x40);
    t = hashContext->state[0];
    out[0] = t >> 24;
    out[1] = t >> 16;
    out[2] = t >> 8;
    out[3] = t;
    t = hashContext->state[1];
    out[4] = t >> 24;
    out[5] = t >> 16;
    out[6] = t >> 8;
    out[7] = t;
    t = hashContext->state[2];
    out[8] = t >> 24;
    out[9] = t >> 16;
    out[10] = t >> 8;
    out[11] = t;
    t = hashContext->state[3];
    out[12] = t >> 24;
    out[13] = t >> 16;
    out[14] = t >> 8;
    out[15] = t;
    t = hashContext->state[4];
    out[16] = t >> 24;
    out[17] = t >> 16;
    out[18] = t >> 8;
    out[19] = t;
    hashContext->bufferedByteCount = 0;
    MIi_CpuClear32(0, &hashContext, 4);
}
