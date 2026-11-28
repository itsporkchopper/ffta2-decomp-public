#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 selectionValues[24]; u8 e; } G;
extern G *gEventScriptManagerControl;
u8 EventScript_GetSelectionValue(u32 selectionIndex)
{
    G *eventScriptManager = gEventScriptManagerControl;
    if (selectionIndex >= 0x18) selectionIndex = 0x17;
    if (eventScriptManager != 0) return eventScriptManager->selectionValues[selectionIndex];
    return 0;
}
