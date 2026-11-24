#include "types.h"
typedef struct { s32 f[5]; } G;
extern G gEventArchiveIndices;
extern u8 gEventMessageIndexReloadPathFmt[];
extern s32 UiResource_LoadFileByMode();
extern s32 Language_GetResourceIndex();
extern void OS_SPrintf();
extern void Mem_Free();
void EventScript_ReloadMessageIndex(void)
{
    u8 buf[0x40];
    if (gEventArchiveIndices.f[1] != 0) {
        Mem_Free();
        gEventArchiveIndices.f[1] = 0;
    }
    OS_SPrintf(buf, gEventMessageIndexReloadPathFmt, Language_GetResourceIndex());
    gEventArchiveIndices.f[1] = UiResource_LoadFileByMode(buf, 9, 0);
}
