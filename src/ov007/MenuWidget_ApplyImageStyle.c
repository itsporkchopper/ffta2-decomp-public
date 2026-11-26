#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct {
    u8 a, b, c;
} E;
extern E gMenuWidgetImageStyleMappings[];
extern u8 *func_020cb344(u32 a);
extern void UiImage_SetTextureRectIndex(u32 a, u32 b);
extern void UiImage_SetPaletteIndex(u32 a, u32 b);

void MenuWidget_ApplyImageStyle(u32 a, u32 b, u32 i)
{
    E *t;
    u8 *p;
    p = func_020cb344(b);
    if (p == 0) {
        return;
    }
    i = 0;
    t = gMenuWidgetImageStyleMappings;
    goto cond;
body:
    {
        E *e = &t[i];
        if (p[4] == e->a) {
            UiImage_SetTextureRectIndex(a, e->b);
            UiImage_SetPaletteIndex(a, e->c);
        }
    }
    i++;
cond:
    if (i < 9) goto body;
}
