#include "types.h"

typedef struct {
    u8 pad[0x6ad];
    u8 f6ad_0 : 2;
    u8 palettePulseSuppressed : 1;
    u8 pad2[2];
    u8 f6b0;
} S;

void UnitActorManager_SetPalettePulseSuppressed(S *actorManager, u32 suppressed)
{
    actorManager = (S *)((u8 *)actorManager + 0x2000);
    actorManager->palettePulseSuppressed = suppressed;
    if (suppressed != 0) {
        suppressed = 0;
    } else {
        suppressed = 0x1f;
    }
    actorManager->f6b0 = suppressed;
}
