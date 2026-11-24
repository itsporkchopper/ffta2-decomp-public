#include "types.h"
typedef struct { s32 f[5]; } G;
extern G gEventArchiveIndices;
extern u8 gEventAllRomIndexPath[], gEventMessageIndexInitPathFmt[], gBtScrAllRomIndexPath[], gEventMidiRomIndexPath[], gEventSeRomIndexPath[];
extern s32 func_020a3f8c();
extern s32 Language_GetResourceIndex();
extern void OS_SPrintf();
void EventScript_BeginArchiveIndexLoads(void)
{
    u8 buf[0x40];
    gEventArchiveIndices.f[0] = func_020a3f8c(gEventAllRomIndexPath, 9, 1);
    OS_SPrintf(buf, gEventMessageIndexInitPathFmt, Language_GetResourceIndex());
    gEventArchiveIndices.f[1] = func_020a3f8c(buf, 9, 1);
    gEventArchiveIndices.f[2] = func_020a3f8c(gBtScrAllRomIndexPath, 9, 1);
    gEventArchiveIndices.f[3] = func_020a3f8c(gEventMidiRomIndexPath, 9, 1);
    gEventArchiveIndices.f[4] = func_020a3f8c(gEventSeRomIndexPath, 9, 1);
}
