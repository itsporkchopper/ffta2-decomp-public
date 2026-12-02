#include "types.h"
#include "save_data.h"
#pragma opt_strength_reduction off
typedef struct { u32 checksum; u16 b; u8 encodingSeed; } EncodedPayloadHeader;
extern u32 Rand_NextU32(u32 a, void *b, u32 c);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 SaveMenu_CalculateBlockChecksum(void *data, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 encodingSeed);
extern u32 SaveMenu_NextEncodingByte(void);

void SaveMenu_EncodeMainPayload(u8 *encodedPayloadOut, SaveMainBlock *payloadSource)
{
    EncodedPayloadHeader *header = (EncodedPayloadHeader *)encodedPayloadOut;
    u32 i;
    u8 *payloadBytes;
    header->checksum = 0;
    header->b = 2;
    header->encodingSeed = Rand_NextU32(0, payloadSource, 2);
    MI_CpuCopy8(payloadSource, encodedPayloadOut + 8, 0x3400);
    header->checksum = SaveMenu_CalculateBlockChecksum(encodedPayloadOut, 0x3408);
    SaveMenu_SetEncodingSeed((s8)header->encodingSeed);
    payloadBytes = encodedPayloadOut + 8;
    i = 0;
    goto c;
b:
    payloadBytes[i] = payloadBytes[i] + SaveMenu_NextEncodingByte();
    i++;
c:
    if (i < 0x3400) goto b;
}
