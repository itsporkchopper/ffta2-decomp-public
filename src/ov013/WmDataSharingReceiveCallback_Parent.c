#include "types.h"

typedef struct {
    u8 p0[0x808];
    u16 f8;
    u8 pa[0xe];
    u16 f18;
    u8 p1a[2];
    u16 f1c;
} B;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 p6[6];
    u32 fc;
    u8 p10[2];
    u16 f12;
    u8 p14[8];
    B *f1c;
} M;

extern void WmDataSharingReceiveData(B *b, u32 v, u32 q);
extern void WmDataSharingSendDataSet(B *b, s32 v);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);

#pragma opt_propagation off
void WmDataSharingReceiveCallback_Parent(M *m)
{
    B *b;
    u32 s;
    u32 one;
    u32 old;
    s32 bit;
    s32 h;
    u16 j;

    b = m->f1c;
    if (b == 0) {
        return;
    }
    if (m->f2 == 0) {
    switch (m->f4) {
    case 0x15:
        WmDataSharingReceiveData(b, m->f12, m->fc);
        WmDataSharingSendDataSet(b, 0);
        return;
    case 7:
        WmDataSharingSendDataSet(b, 0);
        return;
    case 9:
    case 0x1a:
        s = m->f12;
        one = 1;
        old = OS_DisableInterrupts();
        h = b->f8;
        bit = ~(one << s);
        *(u16 *)((u8 *)b + (h << 9)) &= bit;
        if (b->f18 == 1) {
            j = (h + 1) & 3;
            *(u16 *)((u8 *)b + (j << 9)) &= bit;
        }
        OS_RestoreInterrupts(old);
        WmDataSharingSendDataSet(b, 0);
        if (b->f18 == 1) {
            WmDataSharingSendDataSet(b, 0);
        }
        return;
    case 0x19:
        break;
    }
    } else {
        b->f1c = 5;
    }
}
#pragma opt_propagation reset
