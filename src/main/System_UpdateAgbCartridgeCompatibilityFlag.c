#include "types.h"

extern void System_SetAgbCartridgeCompatibilityFlag(u32 a);
extern u32 CTRDG_GetAgbMakerCode(void);
extern u32 CTRDG_GetAgbGameCode(void);

void System_UpdateAgbCartridgeCompatibilityFlag(void)
{
    u32 a, b;
    System_SetAgbCartridgeCompatibilityFlag(0);
    a = CTRDG_GetAgbMakerCode();
    if (a == 0) return;
    b = CTRDG_GetAgbGameCode();
    if (b == 0) return;
    if (a == 0x3130 && b == 0x45584641) {
        System_SetAgbCartridgeCompatibilityFlag(1);
    }
}
