#include "types.h"
typedef struct { u16 f0; u8 pad2[3]; u8 a : 1; u8 b : 1; u8 rest : 6; u16 f6; u32 f8; } Hdr;
u32 CTRDGi_IsAgbCartridgeAtInit(void) {
    Hdr *h = (Hdr *)0x027ffc30;
    return h->a;
}
