#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 pathBuildActivityMask; u32 x; u16 h; u8 b; u8 c; u8 arr[24]; u8 e; } EventPathBuildActivityManagerPrefixView;
extern EventPathBuildActivityManagerPrefixView *gEventScriptManagerControl;
void EventPath_MarkBuildActivity(s32 pathIndex)
{
    EventPathBuildActivityManagerPrefixView *eventScriptManager = gEventScriptManagerControl;
    if (eventScriptManager == 0) return;
    if (pathIndex < 0) return;
    if (pathIndex > 0x10) return;
    eventScriptManager->pathBuildActivityMask |= 1 << pathIndex;
}
