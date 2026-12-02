#include "dgt_hash2.h"

extern void MI_CpuCopy8(const void *, void *, u32);

void DGT_Hash2SetSource(DgtHash2Context *hashContext, const u8 *data, u32 len)
{
    u8 *buf = hashContext->messageBlock.bytes;
    u32 lo;
    u32 fill;

    if (len == 0) {
        return;
    }
    lo = hashContext->bitCountLow + (len << 3);
    if (lo < hashContext->bitCountLow) {
        hashContext->bitCountHigh = hashContext->bitCountHigh + 1;
    }
    hashContext->bitCountHigh = hashContext->bitCountHigh + (len >> 29);
    hashContext->bitCountLow = lo;
    fill = hashContext->bufferedByteCount;
    if (fill != 0) {
        if (fill + len >= 0x40) {
            u32 k = 0x40 - fill;
            MI_CpuCopy8(data, buf + fill, k);
            len -= k;
            data += k;
            gDgtHash2ProcessorAndTestVectors.processBlocks(hashContext, buf, 0x40);
            hashContext->bufferedByteCount = 0;
        } else {
            MI_CpuCopy8(data, buf + fill, len);
            hashContext->bufferedByteCount += len;
            return;
        }
    }
    if (len >= 0x40) {
        u32 n = len & ~0x3f;
        len -= n;
        if (((u32)data & 3) == 0) {
            gDgtHash2ProcessorAndTestVectors.processBlocks(hashContext, data, n);
            data += n;
        } else {
            do {
                MI_CpuCopy8(data, buf, 0x40);
                data += 0x40;
                gDgtHash2ProcessorAndTestVectors.processBlocks(hashContext, buf, 0x40);
                n -= 0x40;
            } while ((s32)n > 0);
        }
    }
    hashContext->bufferedByteCount = len;
    if (len != 0) {
        MI_CpuCopy8(data, buf, len);
    }
}
