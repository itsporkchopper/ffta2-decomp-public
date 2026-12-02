#include "menu_widget_kinds.h"

extern void *UiObj_Create(u32 objectStorage, u32 size, u32 handlerAddress, u32 *initMessage);
extern u32 ClanPub_HandleEntryHeaderMessage(ClanPubEntryHeader *header, u32 message);

ClanPubEntryHeader *ClanPub_CreateEntryHeader(u8 messageOffset, u8 entryIndex, u8 entryCount, u32 layoutResource)
{
    u32 createMessage[3];
    ClanPubEntryHeaderInitArgs args;
    args.messageOffset = messageOffset;
    args.entryIndex = entryIndex;
    args.entryCount = entryCount;
    args.layoutResource = layoutResource;
    createMessage[1] = (u32)&args;
    return UiObj_Create(0, sizeof(ClanPubEntryHeader), (u32)ClanPub_HandleEntryHeaderMessage, createMessage);
}
