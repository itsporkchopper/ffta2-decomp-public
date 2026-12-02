#include "types.h"

typedef struct {
    void *head;
    void *tail;
} NnsArchiveThreadQueue;

typedef struct {
    void *head;
    void *tail;
    u16 count;
    u16 linkOffset;
} NnsArchiveCommandList;

typedef struct {
    NnsArchiveThreadQueue waitQueue;
    void *ownerThread;
    s32 lockCount;
    void *linkPrevious;
    void *linkNext;
} NnsArchiveThreadMutex;

typedef struct {
    u32 threadStorage[0xc0 / sizeof(u32)];
    u64 workerStack[0x400 / sizeof(u64)];
    NnsArchiveThreadQueue threadQueue;
    NnsArchiveThreadMutex mutex;
    NnsArchiveCommandList commandList;
} NnsArchiveStreamThread;

#define STREAM_THREAD_OFFSET(field) ((u32)&((NnsArchiveStreamThread *)0)->field)
typedef char NnsArchiveThreadMutexStart[(STREAM_THREAD_OFFSET(mutex) == 0x4c8) ? 1 : -1];
typedef char NnsArchiveThreadCommandListStart[(STREAM_THREAD_OFFSET(commandList) == 0x4e0) ? 1 : -1];
typedef char NnsArchiveThreadSize[(sizeof(NnsArchiveStreamThread) == 0x4ec) ? 1 : -1];

// linker-alias: gNnsArchiveStreamThreadMutex gNnsArchiveStreamThread 0x4c8 .bss
// linker-alias: gNnsArchiveStreamThreadCommandList gNnsArchiveStreamThread 0x4e0 .bss
NnsArchiveStreamThread gNnsArchiveStreamThread;
