#include "types.h"
typedef struct { u16 a : 2; u16 b : 2; u16 c : 1; } R;
void CTRDGi_ChangeLatestAccessCycle(s32 *out) {
    R *r = (R *)0x4000204;
    u16 *p = (u16 *)r;
    out[0] = (*p & 0xc) >> 2;
    out[1] = (*p & 0x10) >> 4;
    r->b = 3;
    r->c = 0;
}
