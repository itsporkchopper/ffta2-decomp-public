#include "types.h"

typedef struct ClanPubEntryHeaderInitStorage { u8 messageOffset; u8 entryIndex; u8 entryCount; u32 layoutResource; } ClanPubEntryHeaderInitStorage;
extern void UiObj_Create(u32 a, u32 b, u32 c, u32 *d);
extern u32 ClanPub_HandleEntryHeaderMessage(u32 a, u32 b);

void ClanPub_CreateEntryHeader(u8 messageOffset, u8 entryIndex, u8 entryCount, u32 layoutResource)
{
    u32 createMessage[3];
    ClanPubEntryHeaderInitStorage args;
    args.messageOffset = messageOffset;
    args.entryIndex = entryIndex;
    args.entryCount = entryCount;
    args.layoutResource = layoutResource;
    createMessage[1] = (u32)&args;
    UiObj_Create(0, 0x94, (u32)ClanPub_HandleEntryHeaderMessage, createMessage);
}
