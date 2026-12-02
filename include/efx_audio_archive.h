#ifndef EFX_AUDIO_ARCHIVE_H
#define EFX_AUDIO_ARCHIVE_H

#include "snd_player.h"

void EfxAudio_RetainArchive(SndPlayer **playerOut, u8 *archivePath, u32 skipLoad);
void EfxAudio_ReleaseArchive(SndPlayer **playerOut, u8 *archiveName, u32 forceRelease);

#endif
