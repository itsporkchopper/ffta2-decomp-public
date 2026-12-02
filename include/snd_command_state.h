#ifndef SND_COMMAND_STATE_H
#define SND_COMMAND_STATE_H

#include "types.h"

enum {
    SND_COMMAND_POOL_COUNT = 256,
    SND_WAITING_LIST_CAPACITY = 8,
    SND_WAITING_LIST_SLOTS = SND_WAITING_LIST_CAPACITY + 1,
};

typedef struct SndCommandSlot {
    struct SndCommandSlot *next;
    u32 commandId;
    u32 arguments[4];
} SndCommandSlot;

typedef struct {
    SndCommandSlot *freeListHead;
    u32 finishedCommandTag;
    SndCommandSlot *pendingListHead;
    SndCommandSlot *pendingListTail;
    SndCommandSlot *freeListTail;
    s32 waitingListReadIndex;
    s32 waitingListWriteIndex;
    s32 waitingListCount;
    u32 nextCommandTag;
} SndCommandState;

typedef struct {
    s16 variables[16];
    u32 tick;
} SndSharedPlayerState;

typedef struct {
    u32 finishedCommandTag;
    u32 playerStatus;
    u16 stateHalfwords[2];
    u8 reserved[0x14];
    SndSharedPlayerState players[16];
    s16 globalVariables[16];
} SndSharedWorkBuffer;

extern SndCommandSlot gSndCommandPool[SND_COMMAND_POOL_COUNT];
extern SndCommandState gSndCommandState;
extern SndSharedWorkBuffer *gSndSharedWork;

void SNDi_InitSharedWork(SndSharedWorkBuffer *sharedWork);

#endif
