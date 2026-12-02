#include "dgt_hash2.h"

const DgtHash2HmacDescriptor gDgtHash2HmacDescriptorTemplates[3] = {
    { 20, 64, 0, 0, 0, 0, 0 },
    { 20, 64, 0, 0, 0, 0, 0 },
    { 20, 64, 0, 0, 0, 0, 0 },
};

void DGT_Hash2CalcHmac(void *output, void *message, s32 messageLength, void *key, s32 keyLength)
{
    DgtHash2Context context;
    u8 digest[20];
    DgtHash2HmacDescriptor descriptor = gDgtHash2HmacDescriptorTemplates[0];

    descriptor.context = &context;
    descriptor.digest = digest;
    descriptor.reset = DGT_Hash2Reset;
    descriptor.update = DGT_Hash2SetSource;
    descriptor.finalize = DGT_Hash2GetDigest;
    Dgt_ComputeHmac(output, message, messageLength, key, keyLength, &descriptor);
}
