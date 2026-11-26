#pragma opt_strength_reduction off
#include "types.h"

typedef struct E { u8 referenceCount; u8 archivePath[0x43]; u32 player; } E;
extern E gEfxAudioArchiveCache[4];
extern u8 gEfxAudioEmptyArchivePathSentinel[];
extern s32 strcmp(u8 *a, u8 *b);
extern void strcpy(u8 *a, u8 *b);
extern u32 SndPlayer_LoadArchiveAuto(u8 *s);

#pragma opt_lifetimes off
void EfxAudio_RetainArchive(u32 *playerOut, u8 *archivePath, u32 skipLoad)
{
    u8 i = 0;
    E *record;
    E *freeRecord;
    u32 player;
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
            player = SndPlayer_LoadArchiveAuto(archivePath);
        }
        freeRecord->player = player;
        *playerOut = ((volatile E *)freeRecord)->player;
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
