#include "types.h"

typedef struct W {
    u8 pad[0xc4];
    u32 pad0 : 4;
    u32 flag : 1;
    u32 rest : 27;
} W;

extern void UiObj_SetHitRectsEnabled(W *w, u8 b);

void UiObj_SetHitTestEnabled(W *w, u8 b)
{
    if (w != 0) {
        w->flag = b;
    }
    UiObj_SetHitRectsEnabled(w, b);
}
