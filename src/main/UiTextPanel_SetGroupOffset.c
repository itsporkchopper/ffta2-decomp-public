#include "types.h"
typedef struct { u16 a, b; } Pr;
typedef struct { u8 pad[0x7c]; Pr t[1]; } P;
typedef struct { u32 pad[5]; P *f14; } G;
extern G gUiWindows;
void UiTextPanel_SetGroupOffset(u32 i, u32 a, u32 b)
{
    if (gUiWindows.f14 == 0) return;
    gUiWindows.f14->t[i].a = a;
    gUiWindows.f14->t[i].b = b;
}
