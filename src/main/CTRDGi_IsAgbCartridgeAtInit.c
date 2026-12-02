#include "types.h"
typedef struct { u16 f0; u8 pad2[3]; u8 isAgbCartridge : 1; u8 b : 1; u8 rest : 6; u16 f6; u32 f8; } CtrdgHeaderInfo;
u32 CTRDGi_IsAgbCartridgeAtInit(void) {
    CtrdgHeaderInfo *headerInfo = (CtrdgHeaderInfo *)0x027ffc30;
    return headerInfo->isAgbCartridge;
}
