#include "types.h"

typedef struct UiTextPanelTouchAccess {
    u8 pad0[0x88];
    u32 feedbackState : 8;
    u32 f88_pad : 8;
    s32 touchEnabled : 1;
    s32 f88_17 : 3;
    s32 f88_20 : 1;
    u8 pad8c[4];
} UiTextPanelTouchAccess;

extern u32 Touch_GetFlags(UiTextPanelTouchAccess *o);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, s32 x, s32 y, s32 c);

s32 UiTextPanel_PollTouchState(UiTextPanelTouchAccess *panel)
{
    u32 touchFlags;
    s32 r;
    u8 touchPosition[2];

    touchFlags = Touch_GetFlags(panel);
    r = Touch_GetPos(&touchPosition[1], &touchPosition[0]);
    if (panel == 0) return 0;
    if (panel->touchEnabled == 0) return 0;
    if (touchFlags == 0 || r == 0) return 0;
    r = HitRects_FindAt((u8 *)panel + 0x8c, touchPosition[1], touchPosition[0], 1);
    if (r >= 0) {
        if (panel->f88_20 == 0 && (touchFlags & 2) != 0) {
            panel->feedbackState = 1;
            return 3;
        }
        if ((touchFlags & 0xc) != 0) {
            if (panel->f88_20 != 0) panel->feedbackState = 1;
            return 4;
        }
        return 1;
    }
    return 0;
}
