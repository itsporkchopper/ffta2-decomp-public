#include "types.h"

typedef struct W {
    u8 pad[0x8c];
    void *f8c;
} W;

extern void HitRects_SetEnabled(void *p, u32 b);

void UiObj_SetHitRectsEnabled(W *w, u32 b)
{
    if (w == 0 || w->f8c == 0) {
        return;
    }
    HitRects_SetEnabled(w->f8c, (u8)b);
}
