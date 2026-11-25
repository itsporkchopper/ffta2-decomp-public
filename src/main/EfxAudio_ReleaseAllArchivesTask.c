#pragma opt_strength_reduction off
#include "types.h"

typedef struct H { u8 pad[0xa0]; u32 loadFileEntry; } H;
typedef struct E { u8 referenceCount; u8 archivePath[0x43]; H *player; } E;
typedef struct O { u8 pad[0xc]; void (*wait)(u32); } O;
extern E gEfxAudioArchiveCache[4];
extern u32 gEfxAudioArchiveReleaseFinished;
extern s32 FileEntry_IsDone(u32 a);
extern void SndPlayer_UnloadArchive(H *h);
extern void EfxAudio_ClearArchiveRecord(E *e);

#pragma opt_lifetimes off
void EfxAudio_ReleaseAllArchivesTask(O *task)
{
    s32 i;
    E *record;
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
