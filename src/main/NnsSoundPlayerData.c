#include "types.h"

typedef struct {
    void *first;
    void *last;
    u16 count;
    u16 linkOffset;
} NnsSoundList;

typedef struct {
    void *previous;
    void *next;
} NnsSoundLink;

typedef struct NnsSoundPlayer NnsSoundPlayer;

typedef struct {
    void *handle;
    NnsSoundPlayer *owner;
    void *heap;
    NnsSoundLink playerLink;
    NnsSoundLink priorityLink;
    u32 fader[4];
    u8 status;
    u8 startFlag;
    u8 pauseFlag;
    u8 prepareFlag;
    u32 commandTag;
    u16 sequenceKind;
    u16 reserved36;
    u16 sequenceNumber;
    u16 sequenceArchiveIndex;
    u8 playerNumber;
    u8 priority;
    s16 volume;
    u8 initialVolume;
    u8 externalVolume;
    u16 reserved42;
} NnsSequencePlayer;

struct NnsSoundPlayer {
    NnsSoundList playerList;
    NnsSoundList heapList;
    u32 playableSequenceCount;
    u32 allocatableChannelMask;
    u8 volume;
    u8 reserved21[3];
};

typedef char NnsSoundListSize[(sizeof(NnsSoundList) == 0xc) ? 1 : -1];
typedef char NnsSequencePlayerSize[(sizeof(NnsSequencePlayer) == 0x44) ? 1 : -1];
typedef char NnsSoundPlayerSize[(sizeof(NnsSoundPlayer) == 0x24) ? 1 : -1];

NnsSoundList gNnsSequenceFreeList;
NnsSoundList gNnsSequencePriorityList;
NnsSequencePlayer gNnsSequencePlayers[16];
NnsSoundPlayer gNnsPlayers[32];

// linker-alias: gNnsPlayerPlayableSequenceCountView gNnsPlayers 0x18 .bss
// linker-alias: gNnsPlayerAllocatableChannelMaskView gNnsPlayers 0x1c .bss
