#include "types.h"
typedef struct { u16 a : 2; u16 b : 2; u16 c : 1; } R;
void CTRDGi_ChangeLatestAccessCycle(s32 *savedAccessCycles) {
    R *exmemFields = (R *)0x4000204;
    u16 *exmemRaw = (u16 *)exmemFields;
    savedAccessCycles[0] = (*exmemRaw & 0xc) >> 2;
    savedAccessCycles[1] = (*exmemRaw & 0x10) >> 4;
    exmemFields->b = 3;
    exmemFields->c = 0;
}
