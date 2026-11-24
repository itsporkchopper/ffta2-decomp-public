#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 f14;
    u16 f16;
    u32 f18[45];
    u32 fcc[16];
    u32 f10c[16];
    u32 f14c;
    u16 f150;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

typedef struct {
    u16 f0;
    u8 pad[0xfe];
} E;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern void func_0200ab20(void);
extern s32 PXI_IsCallbackReady(s32 a, s32 b);
extern void DC_InvalidateRange(void *p, u32 n);
extern void MI_DmaFill32(u32 a, void *b, s32 c, u32 d);
extern void OS_InitMessageQueue(void *a, void *b, s32 c);
extern void DC_StoreRange(void *p, u32 n);
extern void OS_SendMessage(void *a, void *b, s32 c);
extern void PXI_SetFifoRecvCallback(s32 a, void *f);
extern void func_ov013_02136670(void);
extern void func_ov013_021362c4(void);
extern G gWirelessDriverState;
extern u8 data_ov013_0213f5c8[];
extern u8 data_ov013_0213f5e8[];
extern E data_ov013_0213f660[];

#pragma opt_strength_reduction off

s32 func_ov013_02135ddc(u32 *a, u32 b, u32 c)
{
    u32 s = OS_DisableInterrupts();
    s32 i;
    if (gWirelessDriverState.flag != 0) {
        OS_RestoreInterrupts(s);
        return 3;
    }
    if (a == 0) {
        OS_RestoreInterrupts(s);
        return 6;
    }
    if (b > 3) {
        OS_RestoreInterrupts(s);
        return 6;
    }
    if ((u32)a & 0x1f) {
        OS_RestoreInterrupts(s);
        return 6;
    }
    func_0200ab20();
    if (PXI_IsCallbackReady(10, 1) == 0) {
        OS_RestoreInterrupts(s);
        return 4;
    }
    DC_InvalidateRange(a, c);
    MI_DmaFill32(b, a, 0, c);
    gWirelessDriverState.p = (P *)a;
    a[0] = (u32)a + 0x200;
    gWirelessDriverState.p->f4 = gWirelessDriverState.p->f0 + 0x300;
    gWirelessDriverState.p->fc = gWirelessDriverState.p->f4 + 0x800;
    gWirelessDriverState.p->f10 = gWirelessDriverState.p->fc + 0x100;
    func_ov013_02136670();
    gWirelessDriverState.p->f14 = b;
    gWirelessDriverState.p->f14c = 0;
    gWirelessDriverState.p->f150 = 0;
    i = 0;
    goto c1;
b1:
    gWirelessDriverState.p->fcc[i] = 0;
    gWirelessDriverState.p->f10c[i] = 0;
    i++;
c1:
    if (i < 16) goto b1;
    OS_InitMessageQueue(data_ov013_0213f5c8, data_ov013_0213f5e8, 10);
    i = 0;
    goto c2;
b2:
    data_ov013_0213f660[i].f0 = 0x8000;
    DC_StoreRange(&data_ov013_0213f660[i], 2);
    OS_SendMessage(data_ov013_0213f5c8, &data_ov013_0213f660[i], 1);
    i++;
c2:
    if (i < 10) goto b2;
    PXI_SetFifoRecvCallback(10, func_ov013_021362c4);
    gWirelessDriverState.flag = 1;
    OS_RestoreInterrupts(s);
    return 0;
}
