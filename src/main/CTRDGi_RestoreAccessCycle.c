#include "types.h"
void CTRDGi_RestoreAccessCycle(u32 *savedAccessCycles) {
    u16 *exmemRaw = (u16 *)0x4000204;
    *exmemRaw = (savedAccessCycles[0] << 2) | (*exmemRaw & ~0xc);
    *exmemRaw = (savedAccessCycles[1] << 4) | (*exmemRaw & ~0x10);
}