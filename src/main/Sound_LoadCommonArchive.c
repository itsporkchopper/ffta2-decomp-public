#include "types.h"
extern char gSoundCommonSdatPathFmt[];
extern void OS_SPrintf(char *, const char *, u32);
extern u32 SndPlayer_LoadArchiveAuto(char *);
extern u32 SndPlayer_LoadArchive(char *, u32);
u32 Sound_LoadCommonArchive(u32 a, u32 b, u32 c) {
    char buf[0x40];
    OS_SPrintf(buf, gSoundCommonSdatPathFmt, a);
    if (c == 3) {
        return SndPlayer_LoadArchiveAuto(buf);
    }
    return SndPlayer_LoadArchive(buf, b);
}
