#include "types.h"

typedef struct {
    u8 p0[0x80a];
    u16 fa;
    u8 pc[0xe];
    u16 f1a;
    u16 f1c;
} B;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 p6[4];
    u16 fa;
    u8 pc[0xe];
    u16 f1a;
    u8 p1c[4];
    B *f20;
} M;

extern u8 *WMi_GetSystemWork(void);
extern s32 WM_GetAID(void);
extern void WmDataSharingReceiveCallback_Parent(void);
extern void WmDataSharingReceiveCallback_Child(void);

void WmDataSharingSetDataCallback(M *m)
{
    u8 *g;
    u32 x;
    B *b;
    s32 slot;

    g = WMi_GetSystemWork();
    x = *(u32 *)(g + m->fa * 4 + 0xcc);
    b = *(B **)(g + m->fa * 4 + 0x10c);
    if (x != (u32)WmDataSharingReceiveCallback_Parent && x != (u32)WmDataSharingReceiveCallback_Child) {
        return;
    }
    if (b == 0) {
        return;
    }
    if (b != m->f20) {
        return;
    }
    slot = WM_GetAID();
    if (m->f2 == 0) {
        if (slot != 0) {
            return;
        }
        *(u16 *)((u8 *)b + b->fa * 2 + 0x800) = m->f1a >> 1;
        b->fa = (b->fa + 1) & 3;
    } else if (m->f2 == 10) {
        if (slot != 0) {
            b->fa = (b->fa + 3) & 3;
        }
        b->f1c = 4;
    } else {
        b->f1c = 5;
    }
}
