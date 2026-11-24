#include "types.h"
typedef struct { u8 pad0[8]; u32 f8; u8 pad[0x20 - 0xc]; } S;
typedef struct { u8 pad0[0x1c]; u32 f1c; u32 f20; u32 f24; } G;
extern G gCardCommonAndThreadStack;
extern void CARDi_SetRomOp(u32, u32);
extern BOOL CARDi_ReadFromCache(void *);
void CARDi_ReadCard(S *a) {
    G *g = &gCardCommonAndThreadStack;
    u32 *buf;
    u32 v, m;
    u32 s, i, n;
    for (;;) {
        v = g->f1c;
        m = v & -0x200;
        if (m != v || ((buf = (u32 *)g->f20, (u32)buf & 3) != 0) || g->f24 < 0x200) {
            a->f8 = m;
            buf = (u32 *)((u8 *)a + 0x20);
        }
        CARDi_SetRomOp((m >> 8) | 0xb7000000, m << 24);
        i = 0;
        n = 0;
        *(vu32 *)0x40001a4 = *(u32 *)((u8 *)a + 4);
        do {
            s = *(vu32 *)0x40001a4;
            if (s & 0x800000) {
                u32 d = *(vu32 *)0x4100010;
                if (n < 0x200) {
                    buf[i] = d;
                    n += 4;
                    i++;
                }
            }
        } while (s & 0x80000000);
        if (buf == (u32 *)g->f20) {
            gCardCommonAndThreadStack.f1c += 0x200;
            gCardCommonAndThreadStack.f20 += 0x200;
            if ((gCardCommonAndThreadStack.f24 -= 0x200) != 0) continue;
        } else {
            if (CARDi_ReadFromCache(a) != 0) continue;
        }
        return;
    }
}
