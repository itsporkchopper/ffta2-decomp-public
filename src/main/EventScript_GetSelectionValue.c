#include "types.h"
typedef struct { s32 f0; s32 s[12]; u8 pad[0x474-0x34]; u32 m; u32 x; u16 h; u8 b; u8 c; u8 arr[24]; u8 e; } G;
extern G *gEventScriptManagerControl;
u8 EventScript_GetSelectionValue(u32 i)
{
    G *g = gEventScriptManagerControl;
    if (i >= 0x18) i = 0x17;
    if (g != 0) return g->arr[i];
    return 0;
}
