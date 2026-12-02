#include "types.h"
typedef struct { u16 f0; u8 pad2[3]; u8 a : 1; u8 b : 1; u8 rest : 6; u16 f6; u32 gameCode; } CtrdgHeaderInfo;
extern u32 CTRDGi_IsAgbCartridgeAtInit(void);
u32 CTRDGi_GetAgbGameCodeAtInit(void) {
    u32 gameCode = 0;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        CtrdgHeaderInfo *headerInfo = (CtrdgHeaderInfo *)0x027ffc30;
        gameCode = headerInfo->gameCode;
    }
    return gameCode;
}
