#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u8 p4[4]; u16 f8; u8 pa[0x2c]; u16 f36; u16 f38; u8 p3a[2]; u32 f3c; u8 p40[3]; u8 f43; } A;
extern u32 sSysState;
extern u8 gWhBssDesc[];
extern u32 gWhParentParam[];
extern void (*gWhScanCallback)(void *);
extern u16 gWhAutoConnectFlag;
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WH_StateInStartScan(void);
extern s32 WH_StateInEndScan(void);
extern void DC_InvalidateRange(void *p, s32 n);

static inline s32 chk(A *a)
{
    if (a->f36 >= 0x10) {
        if (a->f38 == 1) return 1;
    }
    return 0;
}

void WH_StateOutStartScan(A *a)
{
    if (a->f2 != 0) {
        WH_SetError(a->f2);
        WH_ChangeSysState(9);
        return;
    }
    if (sSysState != 2) {
        if (WH_StateInEndScan() != 0) return;
        WH_ChangeSysState(9);
        return;
    }
    switch (a->f8) {
    case 3:
        return;
    case 4:
        break;
    case 5: {
        s32 ok;
        DC_InvalidateRange(gWhBssDesc, 0xc0);
        ok = 0; if (a->f36 >= 0x10) { ok = (a->f38 == 1); }
        if (ok) {
            if (a->f3c == gWhParentParam[2]) {
                switch (a->f43 & 3) { case 1: {
                    if (gWhScanCallback != 0) gWhScanCallback(gWhBssDesc);
                    if (gWhAutoConnectFlag != 0) {
                        if (WH_StateInEndScan() != 0) return;
                        WH_ChangeSysState(9);
                        return;
                    }
                }}
            }
        }
        break;
    }
    }
    if (WH_StateInStartScan() != 0) return;
    WH_ChangeSysState(9);
}
