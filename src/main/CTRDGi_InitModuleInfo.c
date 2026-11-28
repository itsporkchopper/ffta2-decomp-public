#include "types.h"
extern struct { u32 f0; } gCtrdgModuleInfoInitStarted;
extern u16 gCtrdgPrivateWork[];
extern u8 gCtrdgHeaderBuffer[];
extern u8 gCtrdgHeaderNintendoLogo[];
extern vu16 abs_04000300;
extern u32 OS_SetIrqMask(u32);
extern void CTRDGi_LockByProcessor(u32, void *);
extern void CTRDGi_ChangeLatestAccessCycle(void *);
extern void CTRDGi_RestoreAccessCycle(void *);
extern void CTRDGi_UnlockByProcessor(u32, void *);
extern void DC_InvalidateRange(void *, u32);
extern void MI_DmaCopy16(u32, u32, void *, u32);
extern BOOL CTRDG_IsExisting(void);
extern void MIi_CpuCopy32(u32, void *, u32);
extern void DC_FlushAll(void);
extern void CTRDGi_SendtoPxi(u32);
extern void WaitByLoop(u32);
#define IME (*(vu16 *)0x4000208)
#define EXMEM (*(vu16 *)0x4000204)
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void CTRDGi_InitModuleInfo(void) {
    u32 s2[2];
    u32 s1[2];
    u32 irq;
    u32 old;
    u32 x;
    u32 t;
    u32 one;
    vu16 *pf;
    if (gCtrdgModuleInfoInitStarted.f0 != 0) return;
    one = 1;
    gCtrdgModuleInfoInitStarted.f0 = one;
    pf = &abs_04000300;
    t = *pf;
    if ((t & 1) == 0) return;
    irq = OS_SetIrqMask(0x40000);
    old = IME;
    IME = 1;
    CTRDGi_LockByProcessor(gCtrdgPrivateWork[1], s2);
    x = (EXMEM & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(s1);
    EXMEM &= ~0x8000;
    DC_InvalidateRange((void *)((u32)gCtrdgHeaderBuffer + 0x80), 0x40);
    MI_DmaCopy16(1, 0x8000080, (void *)((u32)gCtrdgHeaderBuffer + 0x80), 0x40);
    EXMEM = (EXMEM & ~0x8000) | (x << 15);
    CTRDGi_RestoreAccessCycle(s1);
    CTRDGi_UnlockByProcessor(gCtrdgPrivateWork[1], s2);
    if (*(u8 *)0x27fff9b != 0 || *(u8 *)0x27fff9a == 0) {
        s32 i;
        u8 *r = gCtrdgHeaderBuffer;
        x = 0x27ffc30;
        *(u16 *)x = *(u16 *)(r + 0xbe);
        i = 0;
        goto c2;
b2:
        ((u8 *)x)[i + 2] = r[i + 0xb5];
        i++;
c2:
        if (i < 3) goto b2;
        *(u16 *)(x + 6) = *(u16 *)(r + 0xb0);
        *(u32 *)(x + 8) = *(u32 *)(r + 0xac);
        *(u8 *)0x27fff9b = CTRDG_IsExisting() != 0 ? 1 : 0;
        *(u8 *)0x27fff9a = 1;
    }
    MIi_CpuCopy32(0xffff0020, gCtrdgHeaderNintendoLogo, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32)gCtrdgHeaderBuffer - 0x2000000) >> 5 << 6) | 1);
    goto cond;
body:
    WaitByLoop(1);
cond:
    if (gCtrdgPrivateWork[0] != 1) goto body;
    IME;
    IME = old;
    OS_SetIrqMask(irq);
}
