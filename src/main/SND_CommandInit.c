#include "snd_command_state.h"

// linker-alias: gSndCommandPoolEntry140 gSndCommandPool 0xd20 .bss
// linker-alias: gSndLastCommand gSndCommandPool 0x17e8 .bss
__declspec(align(32)) SndCommandSlot gSndCommandPool[SND_COMMAND_POOL_COUNT];
__declspec(align(32)) SndSharedWorkBuffer gSndSharedWorkBuffer;
typedef char SndCommandStateSize[(sizeof(SndCommandState) == 0x24) ? 1 : -1];
SndCommandSlot *gSndWaitingCommandLists[SND_WAITING_LIST_SLOTS];
SndCommandState gSndCommandState;

extern struct { u8 pad[0xac8]; u32 v; } gSndCommandPoolEntry140;
extern SndCommandSlot gSndLastCommand;
extern void SndCommand_InitPxi(void);
extern u32 *SND_AllocCommand(u32);
extern void SND_PushCommand(u32 *);
extern void SND_FlushCommand(u32);
#pragma opt_strength_reduction off
void SND_CommandInit(void) {
    s32 i;
    u32 *command;
    SndCommand_InitPxi();
    gSndCommandState.freeListHead = gSndCommandPool;
    i = 0;
    goto cond;
body:
    gSndCommandPool[i].next = &gSndCommandPool[i + 1];
    i++;
cond:
    if (i < 0xff) goto body;
    gSndCommandPoolEntry140.v = 0;
    gSndCommandState.freeListTail = &gSndLastCommand;
    gSndCommandState.pendingListHead = 0;
    gSndCommandState.pendingListTail = 0;
    gSndCommandState.waitingListCount = 0;
    gSndCommandState.waitingListReadIndex = 0;
    gSndCommandState.waitingListWriteIndex = 0;
    gSndCommandState.nextCommandTag = 1;
    gSndCommandState.finishedCommandTag = 0;
    gSndSharedWork = &gSndSharedWorkBuffer;
    SNDi_InitSharedWork(&gSndSharedWorkBuffer);
    command = SND_AllocCommand(1);
    if (command == 0) return;
    command[1] = 0x1d;
    command[2] = (u32)gSndSharedWork;
    SND_PushCommand(command);
    SND_FlushCommand(1);
}
