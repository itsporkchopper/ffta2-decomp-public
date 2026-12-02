#include "efx_audio_archive.h"

#pragma push
#pragma opt_strength_reduction off

typedef struct {
    u8 referenceCount;
    u8 archivePath[0x43];
    SndPlayer *player;
} EfxAudioArchiveCacheEntry;

EfxAudioArchiveCacheEntry gEfxAudioArchiveCache[4];
u32 gEfxAudioArchiveReleaseFinished = 1;
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void EfxAudio_ClearArchiveRecord(void *record)
{
    MI_CpuFill8(record, 0, 0x48);
}

void EfxAudio_InitArchiveCache(void)
{
    s32 i = 0;
    goto test;
body:
    EfxAudio_ClearArchiveRecord(&gEfxAudioArchiveCache[i]);
    i++;
test:
    if (i < 4) goto body;
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off


void EfxAudio_ResetArchiveCache(void)
{
    s32 i = 0;
    goto test;
body:
    EfxAudio_ClearArchiveRecord(&gEfxAudioArchiveCache[i]);
    i++;
test:
    if (i < 4) goto body;
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off

extern u8 gEfxAudioEmptyArchivePathSentinel[];
extern s32 strcmp(u8 *a, u8 *b);
extern void strcpy(u8 *dst, u8 *src);

#pragma opt_lifetimes off
void EfxAudio_RetainArchive(SndPlayer **playerOut, u8 *archivePath, u32 skipLoad)
{
    u8 i = 0;
    EfxAudioArchiveCacheEntry *record;
    EfxAudioArchiveCacheEntry *freeRecord;
    SndPlayer *player;
    goto t1;
b1:
    record = &gEfxAudioArchiveCache[i];
    if (strcmp(record->archivePath, archivePath) == 0) {
        record->referenceCount = record->referenceCount + 1;
        *playerOut = record->player;
        return;
    }
    i = i + 1;
t1:
    if (i < 4) goto b1;
    i = 0;
    goto t2;
b2:
    freeRecord = &gEfxAudioArchiveCache[i];
    if (strcmp(freeRecord->archivePath, gEfxAudioEmptyArchivePathSentinel) == 0) {
        freeRecord->referenceCount = 1;
        strcpy(freeRecord->archivePath, archivePath);
        if (skipLoad != 0) {
            player = 0;
        } else {
            player = SndPlayer_LoadArchiveAuto((u32)archivePath);
        }
        freeRecord->player = player;
        *playerOut = ((volatile EfxAudioArchiveCacheEntry *)freeRecord)->player;
        return;
    }
    i = i + 1;
t2:
    if (i < 4) goto b2;
    i = 0;
    goto t3;
b3:
    i = i + 1;
t3:
    if (i < 4) goto b3;
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off

typedef struct EfxAudioArchivePathBuffer { u8 path[0x40]; } EfxAudioArchivePathBuffer;
extern const EfxAudioArchivePathBuffer gEfxAudioArchivePathTemplate;
extern void strcat(u8 *dst, u8 *src);

void EfxAudio_ReleaseArchive(SndPlayer **playerOut, u8 *archiveName, u32 forceRelease)
{
    EfxAudioArchivePathBuffer pathBuffer = gEfxAudioArchivePathTemplate;
    u8 i;
    EfxAudioArchiveCacheEntry *record;
    strcat(pathBuffer.path, archiveName);
    i = 0;
    goto test;
body:
    record = &gEfxAudioArchiveCache[i];
    if (strcmp(record->archivePath, pathBuffer.path) == 0) {
        record->referenceCount = record->referenceCount - 1;
        if (forceRelease == 0) {
            if (record->referenceCount != 0) return;
        }
        SndPlayer_UnloadArchive(record->player);
        EfxAudio_ClearArchiveRecord(record);
        *playerOut = 0;
        return;
    }
    i = i + 1;
test:
    if (i < 4) goto body;
    if (forceRelease != 0) {
        *playerOut = 0;
    }
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off

typedef struct EfxAudioArchiveReleaseTaskView { u8 pad[0xc]; void (*wait)(u32); } EfxAudioArchiveReleaseTaskView;
extern u32 FileEntry_IsDone(FileEntrySlot *fileEntry);

#pragma opt_lifetimes off
void EfxAudio_ReleaseAllArchivesTask(EfxAudioArchiveReleaseTaskView *task)
{
    s32 i;
    EfxAudioArchiveCacheEntry *record;
    gEfxAudioArchiveReleaseFinished = 0;
again:
    task->wait(1);
    i = 0;
    goto t1;
b1:
    record = &gEfxAudioArchiveCache[i];
    if (record->player == 0) goto n1;
    if (record->player->loadFileEntry != 0) {
        if (FileEntry_IsDone(record->player->loadFileEntry) == 0) goto n1;
    }
    SndPlayer_UnloadArchive(record->player);
    EfxAudio_ClearArchiveRecord(record);
n1:
    i++;
t1:
    if (i < 4) goto b1;
    i = 0;
    goto t2;
b2:
    if (gEfxAudioArchiveCache[i].referenceCount != 0) goto n2;
    i++;
t2:
    if (i < 4) goto b2;
n2:
    if (i != 4) goto again;
    gEfxAudioArchiveReleaseFinished = 1;
}
#pragma pop

extern void Task_Create(u32 heapId, void *entryPoint, u32 stackByteCount, u32 taskId);

void EfxAudio_RequestArchiveReleaseAll(void)
{
    Task_Create(3, EfxAudio_ReleaseAllArchivesTask, 0x400, 0xad);
}

u32 EfxAudio_IsArchiveReleaseFinished(void)
{
    return gEfxAudioArchiveReleaseFinished;
}

const EfxAudioArchivePathBuffer gEfxAudioArchivePathTemplate = { "sound/effect/" };
