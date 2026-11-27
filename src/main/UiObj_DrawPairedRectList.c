#include "types.h"
typedef struct { u8 pad[0xc]; u16 h; } D;
typedef struct { u8 pad[0xdc]; D *fdc; } O;
extern void UiTexture_DrawPairedRectList(D *d, u32 a, u32 b, u32 c, u32 d2, u32 e);
void UiObj_DrawPairedRectList(O *o, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    D *p;
    if (o == 0 || (p = o->fdc) == 0) return;
    p->h &= ~0x8000;
    UiTexture_DrawPairedRectList(o->fdc, a, b, c, d, e);
}
