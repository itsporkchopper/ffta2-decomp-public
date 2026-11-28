#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 arr[24]; u8 lastWindowChoiceIndex; } G;
extern G *gEventScriptManagerControl;
u8 EventScript_GetLastWindowChoiceIndex(void)
{
    if (gEventScriptManagerControl != 0) return gEventScriptManagerControl->lastWindowChoiceIndex;
    return 0;
}
