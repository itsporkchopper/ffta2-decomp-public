#include "types.h"

extern u32 func_ov007_02136180(u32 a);
extern u32 UiElement_FindById(void *p, u32 i);

u32 MenuWidget_CollectTextChoiceElements(u8 *p, u32 *out)
{
    u32 r = func_ov007_02136180(p[0x1c8]);
    if (r == 2) {
        out[0] = UiElement_FindById(p + 0x24, 4);
        out[1] = UiElement_FindById(p + 0x24, 6);
        out[2] = UiElement_FindById(p + 0x24, 5);
    } else if (r == 3) {
        out[0] = UiElement_FindById(p + 0x24, 4);
        out[1] = UiElement_FindById(p + 0x24, 5);
        out[2] = UiElement_FindById(p + 0x24, 6);
    } else {
        r = 0;
    }
    return r;
}
