#include "types.h"
#include "save_data.h"
typedef struct EncodedSecondaryBlock { u32 checksum; u16 h4; s8 encodingSeed; u8 pad7; u8 payload[0x1600]; } EncodedSecondaryBlock;

extern s8 Rand_NextU32(u32);
extern void MI_CpuCopy8(void *a, u8 *b, u32 n);
extern u32 SaveMenu_CalculateBlockChecksum(EncodedSecondaryBlock *data, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 encodingSeed);
extern u8 SaveMenu_NextEncodingByte(void);

void SaveMenu_BuildEncodedSecondaryBlock(EncodedSecondaryBlock *block, SaveSecondaryBlock *payloadSource)
{
    u32 i;
    u8 *payloadBytes;
    block->checksum = 0;
    block->h4 = 2;
    block->encodingSeed = Rand_NextU32(0);
    MI_CpuCopy8(payloadSource, block->payload, 0x1600);
    block->checksum = SaveMenu_CalculateBlockChecksum(block, 0x1608);
    SaveMenu_SetEncodingSeed(block->encodingSeed);
    payloadBytes = block->payload;
    i = 0;
    goto cond;
body:
    payloadBytes[i] = payloadBytes[i] + SaveMenu_NextEncodingByte();
    i++;
cond:
    if (i < 0x1600) goto body;
}
