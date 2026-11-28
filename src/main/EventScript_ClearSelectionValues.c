#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 selectionValues[24]; u8 e; } G;
extern G *gEventScriptManagerControl;
extern void MI_CpuFill8();
void EventScript_ClearSelectionValues(void)
{
    if (gEventScriptManagerControl == 0) return;
    MI_CpuFill8(gEventScriptManagerControl->selectionValues, 0, 0x18);
}
