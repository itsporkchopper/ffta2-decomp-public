#include "types.h"

extern void System_SetAgbCartridgeCompatibilityFlag(u32 agbCartridgeCompatibilityFlag);
extern u32 CTRDG_GetAgbMakerCode(void);
extern u32 CTRDG_GetAgbGameCode(void);

void System_UpdateAgbCartridgeCompatibilityFlag(void)
{
    u32 makerCode, gameCode;
    System_SetAgbCartridgeCompatibilityFlag(0);
    makerCode = CTRDG_GetAgbMakerCode();
    if (makerCode == 0) return;
    gameCode = CTRDG_GetAgbGameCode();
    if (gameCode == 0) return;
    if (makerCode == 0x3130 && gameCode == 0x45584641) {
        System_SetAgbCartridgeCompatibilityFlag(1);
    }
}
