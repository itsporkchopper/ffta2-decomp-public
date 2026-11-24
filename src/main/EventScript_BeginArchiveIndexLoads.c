#include "types.h"
typedef struct { s32 f[5]; } G;
extern G gEventArchiveIndices;
extern u8 gEventAllRomIndexPath[], gEventMessageIndexInitPathFmt[], gBtScrAllRomIndexPath[], gEventMidiRomIndexPath[], gEventSeRomIndexPath[];
extern s32 UiResource_LoadFileByMode();
extern s32 Language_GetResourceIndex();
extern void OS_SPrintf();
void EventScript_BeginArchiveIndexLoads(void)
{
    u8 buf[0x40];
    gEventArchiveIndices.f[0] = UiResource_LoadFileByMode(gEventAllRomIndexPath, 9, 1);
    OS_SPrintf(buf, gEventMessageIndexInitPathFmt, Language_GetResourceIndex());
    gEventArchiveIndices.f[1] = UiResource_LoadFileByMode(buf, 9, 1);
    gEventArchiveIndices.f[2] = UiResource_LoadFileByMode(gBtScrAllRomIndexPath, 9, 1);
    gEventArchiveIndices.f[3] = UiResource_LoadFileByMode(gEventMidiRomIndexPath, 9, 1);
    gEventArchiveIndices.f[4] = UiResource_LoadFileByMode(gEventSeRomIndexPath, 9, 1);
}
