#include "types.h"

typedef struct {
    u32 taskAddress;
    u8 pad4[0xc8];
    s32 menuObjectId;
    u8 padd0[0x5e4 - 0xd0];
    s32 w5e4;
    u32 w5e8;
    u8 pad5ec[0x605 - 0x5ec - 0];
    u8 b605;
    u8 b606;
    u8 pad607[0x620 - 0x607];
    u32 w620;
} PartyMenuContextAccess;

extern PartyMenuContextAccess *gPartyMenu;
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedCategorySevenEntries(void);

PartyMenuContextAccess *PartyMenu_CreateContext(u32 taskAddress) {
    PartyMenuContextAccess *context = Mem_AllocFromHeap(5, 0x624, 2, 1);
    MI_CpuFill8(context, 0, 0x624);
    context->menuObjectId = -1;
    context->b605 = 0xff;
    context->b606 = 0xff;
    *(u16 *)((u8 *)context + 0x5f2) = 0xffff;
    *(u16 *)((u8 *)context + 0x5ee) = 1;
    *(u16 *)((u8 *)context + 0x5ec) = 1;
    context->w5e8 = 5;
    context->taskAddress = taskAddress;
    context->w5e4 = -1;
    if (Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedCategorySevenEntries() == 0) {
        context->w620 |= 0x100;
    }
    gPartyMenu = context;
    return context;
}
