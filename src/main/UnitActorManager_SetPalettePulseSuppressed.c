#include "types.h"

typedef struct {
    u8 pad[0x6ad];
    u8 f6ad_0 : 2;
    u8 f6ad_2 : 1;
    u8 pad2[2];
    u8 f6b0;
} S;

void UnitActorManager_SetPalettePulseSuppressed(S *s, u32 v)
{
    s = (S *)((u8 *)s + 0x2000);
    s->f6ad_2 = v;
    if (v != 0) {
        v = 0;
    } else {
        v = 0x1f;
    }
    s->f6b0 = v;
}
