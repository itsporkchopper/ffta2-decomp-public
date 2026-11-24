#include "types.h"
void CTRDGi_RestoreAccessCycle(u32 *in) {
    u16 *p = (u16 *)0x4000204;
    *p = (in[0] << 2) | (*p & ~0xc);
    *p = (in[1] << 4) | (*p & ~0x10);
}