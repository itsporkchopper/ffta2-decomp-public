#ifndef DGT_HASH2_H
#define DGT_HASH2_H

#include "types.h"

typedef struct {
    u32 state[5];
    u32 bitCountLow;
    u32 bitCountHigh;
    s32 bufferedByteCount;
    union {
        u32 words[16];
        u8 bytes[64];
    } messageBlock;
    s32 reserved[2];
} DgtHash2Context;

typedef struct {
    void (*processBlocks)(DgtHash2Context *, const void *, u32);
    u8 *expectedDigests[4];
    u8 *samples[4];
    u32 repetitionCounts[4];
} DgtHash2ProcessorAndTestVectors;

typedef struct {
    s32 digestLength;
    s32 blockLength;
    DgtHash2Context *context;
    u8 *digest;
    void (*reset)(DgtHash2Context *);
    void (*update)(DgtHash2Context *, const u8 *, u32);
    void (*finalize)(DgtHash2Context *, u8 *);
} DgtHash2HmacDescriptor;

extern DgtHash2ProcessorAndTestVectors gDgtHash2ProcessorAndTestVectors;

void DGT_Hash2Reset(DgtHash2Context *context);
void DGT_Hash2SetSource(DgtHash2Context *context, const u8 *data, u32 length);
void DGT_Hash2GetDigest(DgtHash2Context *context, u8 *digest);
void Dgt_ComputeHmac(u8 *output, u8 *message, s32 messageLength, u8 *key, s32 keyLength,
                     DgtHash2HmacDescriptor *descriptor);

#endif
