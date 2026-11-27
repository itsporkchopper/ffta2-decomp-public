#include "types.h"

extern void MenuWidget_GetIconGridCellRectangle(u32 o, s32 idx, s16 *out);
extern void MenuWidget_StartOscillatingCellOverlayMove(u32 o, s32 a, s32 b, u32 c);
extern void MenuWidget_StartCellOverlayMove(u32 o, s32 a, s32 b, u32 c);

void MenuWidget_StartGridCellOverlayMove(u8 *p, s32 b, u32 c)
{
    s16 t[4];
    if (*(u32 *)(p + 0x720) != 0 && *(u32 *)(p + 0x718) != 0) {
        MenuWidget_GetIconGridCellRectangle(*(u32 *)(p + 0x720), b, t);
        MenuWidget_StartOscillatingCellOverlayMove(*(u32 *)(p + 0x718), t[0], t[1], c);
        MenuWidget_StartCellOverlayMove(*(u32 *)(p + 0x71c), t[0], t[1], c);
    }
}
