#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 selectionCount; u8 arr[24]; u8 e; } G;
extern G *gEventScriptManagerControl;
void EventScript_SetSelectionCount(u8 selectionCount)
{
    if (gEventScriptManagerControl != 0) gEventScriptManagerControl->selectionCount = selectionCount;
}
