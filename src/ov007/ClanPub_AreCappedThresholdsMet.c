#include "types.h"

extern u8 *func_020bd270(void);

BOOL ClanPub_AreCappedThresholdsMet(u16 *p, s32 a, s32 lim)
{
    s32 v;
    v = a + func_020bd270()[0x25e4];
    if (v > lim) v = lim;
    if (v < p[0]) return 0;
    v = a + func_020bd270()[0x25e5];
    if (v > lim) v = lim;
    if (v < p[1]) return 0;
    v = a + func_020bd270()[0x25e6];
    if (v > lim) v = lim;
    if (v < p[2]) return 0;
    v = a + func_020bd270()[0x25e7];
    if (v > lim) v = lim;
    if (v < p[3]) return 0;
    return 1;
}
