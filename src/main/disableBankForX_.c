#include "types.h"
extern u16 gGxVramLockId;
extern void OSi_UnlockVram(u32, u32);
u32 disableBankForX_(u16 *p) {
    u32 v = *p;
    *p = 0;
    if (v & 0x1) *(vu8 *)0x04000240 = 0;
    if (v & 0x2) *(vu8 *)0x04000241 = 0;
    if (v & 0x4) *(vu8 *)0x04000242 = 0;
    if (v & 0x8) *(vu8 *)0x04000243 = 0;
    if (v & 0x10) *(vu8 *)0x04000244 = 0;
    if (v & 0x20) *(vu8 *)0x04000245 = 0;
    if (v & 0x40) *(vu8 *)0x04000246 = 0;
    if (v & 0x80) *(vu8 *)0x04000248 = 0;
    if (v & 0x100) *(vu8 *)0x04000249 = 0;
    OSi_UnlockVram((u16)v, gGxVramLockId);
    return v;
}
