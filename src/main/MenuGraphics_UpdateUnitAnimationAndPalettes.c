#include "types.h"
typedef struct { u32 f0; void *f4; u8 f8[0x500]; u32 f508; u32 f50c; u32 f510; u32 f514; u8 f518; u8 f519; u8 pad[6]; } Cur;
typedef struct {
    u8 d[0x280]; u8 f280[0x20]; u8 f2a0[0x20]; u8 f2c0[0x20]; void *key; u8 pad[0x0c]; u8 f2f0; u8 f2f1; u8 pad2[2];
} B;
typedef struct { u8 p0[0x90]; B b[0x18]; } GG;
typedef struct { u32 id; void *key; u32 f8; u32 fc; } E16;
extern u8 *gMenuGraphicsUnitResourceState;
typedef struct { u8 pad[0x14]; s32 f14; } H;
extern H gMenuGraphicsSubDisplayTransitionOffsetX;
extern u8 data_0211d304[];
extern void *MenuGraphics_GetSelectedUnit(void);
extern void *MenuGraphics_FindUnitTransferSlot(void *k);
extern void *MenuGraphics_AcquireUnitResourceSlot(void);
extern s32 Unit_TestFlagSafe(void *o, u32 b);
extern void MenuGraphics_QueueUnitResourceTransfers(void *p);
extern void TransferQueue_Push(s32 a, u32 b, void *c, u32 d);
extern u32 MenuGraphics_BeginUnitResourceRead(void *k, void *a, void *b, u32 c);
extern s32 MenuGraphics_PollUnitResourceRead(void *h, u32 a, u32 b, u32 c);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(void *a, void *b, u32 c, u32 d);
extern s32 UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(void *k, u8 *out);
extern void MI_CpuCopy8(void *d, void *s, u32 n);
extern void Palette_Desaturate(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb31G10B0(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb20G31B10(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb20G10B31(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb31G20B10(void *a, void *b, u32 c, u32 d);
extern s32 ItemData_IsWeapon(void *k);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuGraphics_UpdateUnitAnimationAndPalettes(void)
{
    s32 i;
    Cur *cur;
    void *key;
    u8 *g;
    s32 nv;
    E16 *e;
    B *b;
    u8 sp0;
    g = gMenuGraphicsUnitResourceState;
    cur = (Cur *)(g + 0x4778) + *(u8 *)(g + 0x4770);
    key = MenuGraphics_GetSelectedUnit();
    if (gMenuGraphicsUnitResourceState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 10 || cur == 0) return;
    if (cur->f4 == key) {
        switch (cur->f0) {
        case 1:
            cur->f510 = MenuGraphics_BeginUnitResourceRead(cur->f4, &cur->f508, &cur->f50c, 0);
            cur->f0 = 2;
            break;
        case 2:
            if (MenuGraphics_PollUnitResourceRead(&cur->f508, 0, 0, cur->f510) != 0) {
                MenuGraphics_CopyUnitImageFromReadBuffer(cur->f8, &cur->f510, 1, 0);
                MenuGraphics_CopyUnitImageFromReadBuffer(cur->f8 + 0x280, &cur->f510, 2, 1);
                cur->f0 = 3;
            }
            break;
        case 3:
            {
                E16 *e3;
                u32 lim;
                e3 = MenuGraphics_FindUnitTransferSlot(key);
                lim = 0xc;
                if (e3 == 0) break;
                if (Unit_TestFlagSafe(key, 0x16) != 0) lim >>= 1;
                else if (Unit_TestFlagSafe(key, 0x17) != 0) lim <<= 1;
                if (*(s32 *)(gMenuGraphicsUnitResourceState + 0x56d8) != 0) {
                    cur->f514++;
                    if (cur->f514 > lim) {
                        cur->f514 = 0;
                        cur->f518++;
                        if (cur->f518 == 4) cur->f518 = 0;
                    }
                }
                if (Unit_TestFlagSafe(key, 0x18) != 0 || Unit_TestFlagSafe(key, 3) != 0 || Unit_TestFlagSafe(key, 9) != 0) {
                    cur->f518 = 0;
                    cur->f514 = 0;
                }
                if (cur->f518 != cur->f519) {
                    u32 c = data_0211d304[cur->f518];
                    if (c == 0) MenuGraphics_QueueUnitResourceTransfers(e3);
                    else TransferQueue_Push(0x23, e3->f8, cur->f8 + (c - 1) * 0x280, 0x280);
                    cur->f519 = cur->f518;
                }
            }
            break;
        }
    } else {
        void *r = MenuGraphics_AcquireUnitResourceSlot();
        i = 0;
        goto c0;
b0:
        if (r == (void *)((Cur *)(gMenuGraphicsUnitResourceState + 0x4778) + i)) {
            *(u8 *)(gMenuGraphicsUnitResourceState + 0x4770) = i;
            goto done;
        }
        i++;
c0:
        if (i < 3) goto b0;
done:
        ;
    }
    i = 0;
    goto c1;
b1:
    {
        b = &((GG *)gMenuGraphicsUnitResourceState)->b[i];
        if (b->key == 0) goto nx;
        e = MenuGraphics_FindUnitTransferSlot(b->key);
        if (e == 0 || e->fc == 0) goto nx;
        nv = UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(b->key, &sp0) & 0xff;
        if (nv != b->f2f0) {
            b->f2f1 = sp0;
            if (sp0 == 0 || nv == 0) {
                MI_CpuCopy8(b->f280, b->f2a0, 0x20);
            } else {
                b->f2f0 = nv;
                switch (nv & 0xff) {
                case 1:
                    Palette_Desaturate(b->f2c0, b->f280, sp0, 0x10);
                    MI_CpuCopy8(b->f2c0, b->f2a0, 0x20);
                    break;
                case 2:
                    Palette_TintByGrayLevelToRgb31G10B0(b->f2c0, b->f280, sp0, 0x10);
                    MI_CpuCopy8(b->f2c0, b->f2a0, 0x20);
                    break;
                case 3:
                    Palette_TintByGrayLevelToRgb20G31B10(b->f2c0, b->f280, sp0, 0x10);
                    MI_CpuCopy8(b->f2c0, b->f2a0, 0x20);
                    break;
                case 4:
                    Palette_TintByGrayLevelToRgb20G10B31(b->f2c0, b->f280, sp0, 0x10);
                    MI_CpuCopy8(b->f2c0, b->f2a0, 0x20);
                    break;
                case 5:
                    Palette_TintByGrayLevelToRgb31G20B10(b->f2c0, b->f280, sp0, 0x10);
                    MI_CpuCopy8(b->f2c0, b->f2a0, 0x20);
                    break;
                }
            }
        } else {
            if (sp0 == b->f2f1 || nv == 0) goto nx;
            b->f2f1 = sp0;
            if (sp0 == 0) MI_CpuCopy8(b->f280, b->f2a0, 0x20);
            else MI_CpuCopy8(b->f2c0, b->f2a0, 0x20);
        }
        TransferQueue_Push(0x1e, e->fc, b->f2a0, 0x20);
    }
nx:
    i++;
c1:
    if (i < 0x18) goto b1;
}
