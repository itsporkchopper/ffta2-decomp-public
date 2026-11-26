#include "types.h"

typedef struct F8 { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } F8;
extern F8 *UiElement_FindById(u8 *p, u32 n);

void MenuWidget_SetOscillatingCellOverlayVisibility(u8 *p, u32 v)
{
    F8 *r;
    if (p == 0) {
        return;
    }
    r = UiElement_FindById(p + 0x24, 0);
    r->f = v;
}
