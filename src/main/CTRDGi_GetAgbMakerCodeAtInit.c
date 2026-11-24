#include "types.h"
typedef struct { u16 f0; u8 pad2[3]; u8 a : 1; u8 b : 1; u8 rest : 6; u16 f6; u32 f8; } Hdr;
extern u32 CTRDGi_IsAgbCartridgeAtInit(void);
u32 CTRDGi_GetAgbMakerCodeAtInit(void) {
    u32 r = 0;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        Hdr *h = (Hdr *)0x027ffc30;
        r = h->f6;
    }
    return r;
}
