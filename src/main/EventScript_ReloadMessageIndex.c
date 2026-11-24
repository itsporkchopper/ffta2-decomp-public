#include "types.h"
typedef struct { s32 f[5]; } G;
extern G gEventArchiveIndices;
extern u8 gEventMessageIndexReloadPathFmt[];
extern s32 func_020a3f8c();
extern s32 func_0201d63c();
extern void OS_SPrintf();
extern void Mem_Free();
void EventScript_ReloadMessageIndex(void)
{
    u8 buf[0x40];
    if (gEventArchiveIndices.f[1] != 0) {
        Mem_Free();
        gEventArchiveIndices.f[1] = 0;
    }
    OS_SPrintf(buf, gEventMessageIndexReloadPathFmt, func_0201d63c());
    gEventArchiveIndices.f[1] = func_020a3f8c(buf, 9, 0);
}
