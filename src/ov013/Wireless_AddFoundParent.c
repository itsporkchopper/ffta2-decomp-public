#include "types.h"

typedef struct { u32 w[48]; } E;
typedef struct { u8 p[4]; u8 k0, k1, k2, k3, k4, k5; } A;
extern E gWirelessFoundParents[];
extern u8 gWirelessFoundParentBssidByte0[];
extern u8 gWirelessFoundParentBssidByte1[];
extern u8 gWirelessFoundParentBssidByte2[];
extern u8 gWirelessFoundParentBssidByte3[];
extern u8 gWirelessFoundParentBssidByte4[];
extern u8 gWirelessFoundParentBssidByte5[];
extern s32 gWirelessFoundParentCount;
extern s32 gWirelessSelectedParentIndex;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void Wireless_AddFoundParent(A *a)
{
    signed long i;
    s32 m4;
    s32 m3;
    s32 m2;
    s32 m1;
    s32 m0;
    u8 c;
    i = 0;
    goto cond;
body:
    m4 = 0; m3 = 0; m2 = 0; m1 = 0; m0 = 0;
    if ((c = gWirelessFoundParentBssidByte0[i * 0xc0], c == a->k0) && (c = gWirelessFoundParentBssidByte1[i * 0xc0], c == a->k1)) m0 = 1;
    if (m0) { if ((c = gWirelessFoundParentBssidByte2[i * 0xc0], c == a->k2)) m1 = 1; }
    if (m1) { if ((c = gWirelessFoundParentBssidByte3[i * 0xc0], c == a->k3)) m2 = 1; }
    if (m2) { if ((c = gWirelessFoundParentBssidByte4[i * 0xc0], c == a->k4)) m3 = 1; }
    if (m3) { if ((c = gWirelessFoundParentBssidByte5[i * 0xc0], c == a->k5)) m4 = 1; }
    if (m4) goto done;
    i++;
cond:
    if (i < gWirelessFoundParentCount) goto body;
done:
    if (i < gWirelessFoundParentCount) return;
    gWirelessSelectedParentIndex = 0;
    gWirelessFoundParents[gWirelessFoundParentCount] = *(E *)a;
    gWirelessFoundParentCount++;
}
