#pragma opt_strength_reduction off
#include "types.h"

typedef struct E { u8 referenceCount; u8 archivePath[0x43]; u32 player; } E;
typedef struct Buf { u8 path[0x40]; } Buf;
extern E gEfxAudioArchiveCache[4];
extern Buf gEfxAudioArchivePathTemplate;
extern void strcat(u8 *b, u8 *s);
extern s32 strcmp(u8 *a, u8 *b);
extern void SndPlayer_UnloadArchive(u32 h);
extern void EfxAudio_ClearArchiveRecord(E *e);

void EfxAudio_ReleaseArchive(u32 *playerOut, u8 *archiveName, u32 forceRelease)
{
    Buf pathBuffer = gEfxAudioArchivePathTemplate;
    u8 i;
    E *record;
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
