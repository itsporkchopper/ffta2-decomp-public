#include "types.h"
typedef struct { u16 f0; u8 pad2[3]; u8 a : 1; u8 b : 1; u8 rest : 6; u16 f6; u32 f8; } Hdr;
typedef struct { u32 f0; u32 f4; } S;
extern struct { u8 pad[6]; u16 f6; } gCtrdgAccessEnabled;
extern void CTRDGi_LockByProcessor(u32, S *);
extern void CTRDGi_ChangeLatestAccessCycle(S *);
extern void CTRDGi_RestoreAccessCycle(S *);
extern void CTRDGi_UnlockByProcessor(u32, S *);
BOOL CTRDG_IsExisting(void) {
    S lockState;
    S accessCycleState;
    u32 result = 1;
    Hdr *h = (Hdr *)0x027ffc30;
    u8 *rom;
    u32 c;
    if (h->f0 == 0xffff) return 0;
    if (h->b == 1) return 0;
    CTRDGi_LockByProcessor(gCtrdgAccessEnabled.f6, &lockState);
    CTRDGi_ChangeLatestAccessCycle(&accessCycleState);
    rom = (u8 *)0x8000000;
    c = rom[0xb2];
    if (c == 0x96) {
        if (h->f0 != *(u16 *)(rom + 0xbe)) goto fail;
    }
    if (c != 0x96) {
        if (h->f0 != *(u16 *)0x801fffe) goto fail;
    }
    if (h->f8 != *(u32 *)(rom + 0xac) && h->a != 0) {
fail:
        result = 0;
        h->b = 1;
    }
    CTRDGi_RestoreAccessCycle(&accessCycleState);
    CTRDGi_UnlockByProcessor(gCtrdgAccessEnabled.f6, &lockState);
    return result;
}
