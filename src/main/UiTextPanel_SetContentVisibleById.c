#include "types.h"
typedef struct { u32 pad0[2]; u32 pad1 : 22; u32 f : 1; } E;
typedef struct { u32 pad; E **arr; u32 n; } L;
typedef struct { u8 pad[0x24]; L sub; u8 pad2[0x60 - 0xc]; } P;
extern P *UiTextPanel_FindById(s32);
extern void HitRects_SetEnabled(void *, u32);
void UiTextPanel_SetContentVisibleById(s32 panelId, u32 visible)
{
    P *panel = UiTextPanel_FindById(panelId);
    u32 i;
    E *e;
    if (panel == 0) return;
    i = 0; e = 0;
    goto c;
body:
    if (&panel->sub != 0) e = panel->sub.arr[i];
    i++;
    e->f = visible;
c:  if (i < panel->sub.n) goto body;
    HitRects_SetEnabled((u8 *)panel + 0x8c, visible & 0xff);
}
