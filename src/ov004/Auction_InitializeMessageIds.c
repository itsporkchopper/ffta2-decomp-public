#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G gAuction;
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);

void Auction_InitializeMessageIds(s32 a)
{
    u16 baseMessageId;
    *(u16 *)(gAuction.q + 0x8d00 + 0xa0) = 0xabea;
    if (Auction_GetAssignmentGroupFlagMaskOne(a) == 0) {
        baseMessageId = 0xabe9;
        *(u16 *)(gAuction.q + 0x8d00 + 0x9e) = baseMessageId;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa2) = baseMessageId + 2;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa4) = baseMessageId + 3;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa6) = baseMessageId + 4;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa8) = baseMessageId + 5;
        *(u16 *)(gAuction.q + 0x8d00 + 0xaa) = baseMessageId + 6;
    } else {
        baseMessageId = 0xabf0;
        *(u16 *)(gAuction.q + 0x8d00 + 0x9e) = baseMessageId;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa2) = baseMessageId + 1;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa4) = baseMessageId + 2;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa6) = baseMessageId + 3;
        *(u16 *)(gAuction.q + 0x8d00 + 0xa8) = baseMessageId + 4;
        *(u16 *)(gAuction.q + 0x8d00 + 0xaa) = baseMessageId + 5;
    }
}
