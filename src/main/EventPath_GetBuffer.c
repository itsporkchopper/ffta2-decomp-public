#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 arr[24]; u8 e; } G;
extern G *gEventScriptManagerControl;
u8 *EventPath_GetBuffer(s32 pathIndex)
{
    G *manager = gEventScriptManagerControl;
    if (manager == 0) return 0;
    if (pathIndex < 0 || pathIndex > 0x10) return 0;
    return (u8 *)manager + 0x34 + pathIndex * 0x40;
}
