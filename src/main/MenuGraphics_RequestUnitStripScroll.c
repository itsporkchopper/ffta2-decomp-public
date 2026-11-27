#include "types.h"
typedef struct { s32 id; s16 f4; s16 f6; u16 f8; s16 fa; s16 fc; u8 pad[2]; u8 sub[0x1c]; u8 f2c; u8 b2d : 1; u8 pad3[2]; } Ent;
typedef struct { Ent e[9]; s32 f1b0; s32 f1b4; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; u8 pad[0x6c0 - 0x1c8]; u8 f6c0; u8 pad2[0x14]; u8 f6d5; u8 f6d6; u8 pad3[0x1d]; s32 f6f4; u8 pad4[0x76c - 0x6f8]; u8 f76c; u8 pad5[0x864 - 0x76d]; u32 f864; } G5;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; u8 pad3[0x3c]; s32 f54; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern G5 data_02130510;
extern s32 data_02130c04[];
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern s16 gMenuGraphicsFirstStripSlotXStep[];
extern void MI_CpuFill8(void *, s32, s32);
extern s32 MenuGraphics_RequestUnitSelection(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Array_ContainsPointer(s32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(s32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern s32 Unit_GetProperty(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, s32);
extern float _fflt(s32);
extern float _fmul(float, float);
extern s32 _ffix(float);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 MenuGraphics_RequestUnitStripScroll(s32 mode) {
    s32 x;
    s32 base;
    u8 n;
    u8 y;
    Ent *e;
    u8 i;
    s32 b[9];
    s32 a[4];
    MI_CpuFill8(b, 0, 0x24);
    MI_CpuFill8(a, 0, 0x10);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    if (data_02130510.f1b0 != 1) {
        return 0;
    }
    if (((data_02130510.f864 << 27) >> 31) == 0) {
        return 0;
    }
    data_02130510.f1b4 = mode;
    switch (mode) {
    case 0:
        break;
    case 2:
    case 4:
        if (data_02130510.f6d6 != 0) {
            n = data_02130510.f76c;
            if (n <= 6 && data_02130510.f6c0 == n) {
                MenuGraphics_RequestUnitSelection(data_02130510.f6f4);
                if (data_02130510.f76c == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            i = 0;
            base = data_02130510.f6c0 - 4;
            goto c1;
        b1:
            { s32 xx = base + i;
            if (n > 6) goto wa;
            if (xx < 0 || xx >= n) goto n1;
            goto st1;
        wa:
            goto wb;
        wc:
            xx += n;
        wb:
            if (xx < 0) goto wc;
            goto we;
        wd:
            xx -= n;
        we:
            if (xx >= n) goto wd;
        st1:
            b[i] = data_02130c04[xx]; }
        n1:
            i++;
        c1:
            if (i < 9) goto b1;
            data_02130510.f6c0 = data_02130510.f6c0 + 1;
            if (data_02130510.f6c0 == data_02130510.f76c + 1) {
                data_02130510.f6c0 = 1;
            }
        } else {
            i = 1;
            goto c2;
        b2:
            x = i - 1;
            a[x] = data_02130510.e[i].id;
            i++;
        c2:
            if (i <= 4) goto b2;
            Battle_CopyCachedUnitOrder(b, data_02130510.f6c0 - 4, 9);
            i = 0;
            goto c3;
        b3:
            b[i] = a[i];
            i++;
        c3:
            if (i < 4) goto b3;
            data_02130510.f6c0 = data_02130510.f6c0 + 1;
            if (data_02130510.f6c0 > 0x14) {
                data_02130510.f6c0 = 0x14;
                return 0;
            }
        }
        break;
    case 1:
    case 3:
        if (data_02130510.f6d6 != 0) {
            n = data_02130510.f76c;
            if (n <= 6 && data_02130510.f6c0 == 1) {
                MenuGraphics_RequestUnitSelection(data_02130c04[n - 1]);
                if (data_02130510.f76c == 1) {
                    Sound_PlayMenuEffect(8);
                }
                return 1;
            }
            i = 0;
            base = data_02130510.f6c0 - 6;
            goto c4;
        b4:
            { s32 xx = base + i;
            if (n > 6) goto xa;
            if (xx < 0 || xx >= n) goto n4;
            goto st4;
        xa:
            goto xb;
        xc:
            xx += n;
        xb:
            if (xx < 0) goto xc;
            goto xe;
        xd:
            xx -= n;
        xe:
            if (xx >= n) goto xd;
        st4:
            b[i] = data_02130c04[xx]; }
        n4:
            i++;
        c4:
            if (i < 9) goto b4;
            data_02130510.f6c0 = data_02130510.f6c0 - 1;
            if ((data_02130510.f6c0 & 0xff) == 0) {
                data_02130510.f6c0 = data_02130510.f76c;
            }
        } else {
            i = 0;
            a[0] = 0;
            goto c5;
        b5:
            x = i + 1;
            a[x] = data_02130510.e[i].id;
            i++;
        c5:
            if (i < 4) goto b5;
            Battle_CopyCachedUnitOrder(b, data_02130510.f6c0 - 6, 9);
            i = 0;
            goto c6;
        b6:
            if (a[i] != 0) {
                b[i] = a[i];
            }
            i++;
        c6:
            if (i < 4) goto b6;
            data_02130510.f6c0 = data_02130510.f6c0 - 1;
            if ((data_02130510.f6c0 & 0xff) == 0) {
                data_02130510.f6c0 = 1;
                return 0;
            }
        }
        break;
    }
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    gMenuGraphicsSubDisplayTransitionOffsetX.f54 = b[4];
    switch (mode) {
    case 0:
        break;
    case 2:
    case 4:
        if (Array_ContainsPointer(data_02130510.e[0].id, b, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(data_02130510.e[0].id);
        }
        MenuGraphics_EnsureUnitStripTransfers(b);
        i = 0;
        goto c7;
    b7:
        e = &data_02130510.e[i];
        e->id = b[i];
        e->b2d = (Unit_GetProperty(e->id, 8) & 1) != 0;
        e->f4 = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (i + 1) * 2);
        e->fa = gMenuGraphicsUnitStripFirstSlotX[i];
        if ((u8)(i + 253) <= 1) {
            e->fc = FX_DivS32((e->fa - e->f4) << 1, 10);
        } else {
            e->fc = FX_DivS32(e->fa - e->f4, 10);
        }
        MenuGraphics_RebuildUnitStatusIconSelection(e->sub, e->id);
        i++;
    c7:
        if (i < 9) goto b7;
        data_02130510.f1b0 = 2;
        data_02130510.f1b8 = 0x1000;
        data_02130510.f1bc = 0x500;
        data_02130510.f1c0 = 0x2000;
        data_02130510.f1c4 = 0x200;
        if (mode == 4) {
            i = 0;
            goto c8;
        b8:
            { s32 xx = i * 0x30;
            u8 *q = (u8 *)gMenuGraphicsFirstStripSlotXStep;
            *(s16 *)(q + xx) = _ffix(_fmul(_fflt(*(s16 *)(q + xx)), 2.0f)); }
            i++;
        c8:
            if (i < 9) goto b8;
            data_02130510.f1bc = _ffix(_fmul(_fflt(data_02130510.f1bc), 2.0f));
            data_02130510.f1c4 = _ffix(_fmul(_fflt(data_02130510.f1c4), 2.0f));
            data_02130510.f6d5 = 10;
        }
        break;
    case 1:
    case 3:
        if (Array_ContainsPointer(data_02130510.e[8].id, b, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(data_02130510.e[8].id);
        }
        MenuGraphics_EnsureUnitStripTransfers(b);
        i = 0;
        goto c9;
    b9:
        e = &data_02130510.e[i];
        e->id = b[i];
        e->b2d = (Unit_GetProperty(e->id, 8) & 1) != 0;
        if (i == 0) goto sk;
        e->f4 = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (i - 1) * 2);
    sk:
        e->fa = gMenuGraphicsUnitStripFirstSlotX[i];
        if ((u8)(i + 252) <= 1) {
            e->fc = FX_DivS32((e->fa - e->f4) << 1, 10);
        } else {
            e->fc = FX_DivS32(e->fa - e->f4, 10);
        }
        MenuGraphics_RebuildUnitStatusIconSelection(e->sub, e->id);
        i++;
    c9:
        if (i < 9) goto b9;
        data_02130510.f1b0 = 2;
        data_02130510.f1b8 = 0x1000;
        data_02130510.f1bc = 0x500;
        data_02130510.f1c0 = 0x2000;
        data_02130510.f1c4 = 0x200;
        if (mode == 3) {
            i = 0;
            goto c10;
        b10:
            { s32 xx = i * 0x30;
            u8 *q = (u8 *)gMenuGraphicsFirstStripSlotXStep;
            *(s16 *)(q + xx) = _ffix(_fmul(_fflt(*(s16 *)(q + xx)), 2.0f)); }
            i++;
        c10:
            if (i < 9) goto b10;
            data_02130510.f1bc = _ffix(_fmul(_fflt(data_02130510.f1bc), 2.0f));
            data_02130510.f1c4 = _ffix(_fmul(_fflt(data_02130510.f1c4), 2.0f));
            data_02130510.f6d5 = 10;
        }
        break;
    }
    data_02130510.f864 |= 6;
    data_02130510.f864 &= ~1;
    data_02130510.f864 |= 9;
    return 1;
}
