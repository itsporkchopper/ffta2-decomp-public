#include "types.h"

typedef struct Ent { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } Ent;
extern Ent *UiElement_FindById(u8 *p, u32 n);

void MenuWidget_SetScrollIndicatorVisibility(u8 *p, u32 k, u32 v)
{
    u32 n;
    if (p == 0) {
        return;
    }
    switch (k) {
    case 0: n = 0; break;
    case 1: n = 1; break;
    case 2: n = 2; break;
    case 3: n = 3; break;
    default: return;
    }
    UiElement_FindById(p + 0x24, n)->f = v;
}
