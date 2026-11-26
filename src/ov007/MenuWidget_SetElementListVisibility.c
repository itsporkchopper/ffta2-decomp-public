#include "types.h"

typedef struct {
    u32 f0, f4;
    u32 pad : 22;
    u32 b22 : 1;
    u32 pad2 : 9;
} P;
extern P *UiElement_FindById(u8 *a, u32 id);

void MenuWidget_SetElementListVisibility(u8 *a, u16 *ids, s32 n, u32 flag)
{
    s32 i = 0;
    goto cond;
body:
    {
        P *p = UiElement_FindById(a + 0x24, ids[i]);
        if (ids[i] == 0x3c) {
            p->b22 = 0;
        } else {
            p->b22 = flag;
        }
        i++;
    }
cond:
    if (i < n) goto body;
}
