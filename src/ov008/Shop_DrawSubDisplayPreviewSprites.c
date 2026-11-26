#include "types.h"

typedef struct {
    u32 a;
    u32 b;
} E8;

typedef struct {
    u16 h[3];
    u16 f6;
    u16 f8;
    u8 pad_a[6];
    u8 f10;
    u8 f11;
    s8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 pad_16[0x48 - 0x16];
    s16 f48;
    u8 pad_4a[2];
    u8 f4c;
    u8 flag0 : 1;
    u8 flag1 : 1;
} S;

typedef struct {
    u8 *p;
    u8 pad[0xc];
    u8 f10;
} G;

extern S (data_ov008_02139b60);
extern G (gShop);
extern u32 (gShopSubDisplaySpriteLoad[10]);
extern s16 (data_ov008_02139c6c[]);
extern u8 (data_ov008_02139b6a[]);
extern u8 (data_ov008_02139b6d[]);


extern void SubOam_ClearRange(s32 a, s32 b);
extern void MenuGraphics_DrawSubSprites(s32 a, void *p, s32 b, s32 c, u32 d, u32 e, s32 f, u32 g);
extern void MenuGraphics_DrawSubSpriteRange(void *p, u8 a, s8 b, s32 c, s16 d, u32 e, u32 f, s8 g);
extern void MenuGraphics_QueueSubOam(void);
extern u32 func_020cb60c(u32 v);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Shop_GetRecipeSlotIndicatorGroup(u32 a, u8 b);

#define TAB ((E8 *)gShopSubDisplaySpriteLoad[3])
#define C data_ov008_02139c6c
#define B data_ov008_02139b60
#define G40 gShop

#pragma optimization_level 2
void Shop_DrawSubDisplayPreviewSprites(void)
{
    s32 i;
    s32 j;
    s32 t;
    s32 k;
    s32 m;
    s32 idx;
    s32 v;
    s32 ka;
    s32 kb;
    s32 mb;
    s32 kc;
    u8 buf[8];

    SubOam_ClearRange(0, -1);
    i = 0;
    goto c1;
b1:
    k = 0;
    MenuGraphics_DrawSubSprites(-1, &TAB[data_ov008_02139b6a[i] + 0x20], C[4], (s16)(C[6] * i + C[5]), 3, 0, -1, 0);
    if (i == B.f12) {
        k = 3;
    }
    idx = i + 7 + k;
    MenuGraphics_DrawSubSpriteRange(&TAB[idx], 0, 0, 0x80, 0x60, 3, 0, -1);
    if (B.flag1 == 1 && B.h[i] != 0) {
        v = 3;
    } else {
        v = 4;
    }
    MenuGraphics_DrawSubSpriteRange(&TAB[idx], 1, -1, 0x80, 0x60, 3, 0, v);
    j = 0;
    goto c2;
b2:
    m = 0;
    if (data_ov008_02139b6d[i] & (1 << j)) {
        v = 3;
    } else {
        v = 4;
    }
    if (B.f8 != 0) {
        if (B.f14 & (1 << j)) {
            m = -3;
        }
    }
    MenuGraphics_DrawSubSpriteRange(&TAB[i + 0xf], j, j, 0x80, m + 0x60, 1, 0, v);
    j++;
c2:
    if (j < 5) goto b2;
    i++;
c1:
    if (i < B.f11) goto b1;
    if (B.flag1 == 1) {
        j = 0x12;
        switch (B.f11) {
        case 2:
            if (B.f8 != 0) {
                j = 0x13;
            } else if (B.h[0] != 0) {
                j = 0x1a;
            } else if (B.h[1] != 0) {
                j = 0x1b;
            } else if (B.h[2] != 0) {
                j = 0x1c;
            }
            break;
        case 3:
            if (B.f8 == 0) {
                if (B.h[0] != 0) {
                    if (B.h[1] != 0) {
                        j = 0x14;
                    } else if (B.h[2] != 0) {
                        j = 0x16;
                    } else {
                        j = 0x1a;
                    }
                } else if (B.h[1] != 0) {
                    if (B.h[2] != 0) {
                        j = 0x15;
                    } else {
                        j = 0x1b;
                    }
                } else {
                    j = 0x1c;
                }
            }
        }
        i = 0;
        goto c3;
b3:
        if (B.f14 & (1 << i)) {
            MenuGraphics_DrawSubSprites(-1, &TAB[j], (s16)((u8)(C[15] * (4 - i)) + 0x80), 0x60, 2, 0, -1, 0);
        }
        i++;
c3:
        if (i < 5) goto b3;
    }
    if (B.f10 == 1) {
        j = func_020cb60c(B.f6);
        MI_CpuFill8(buf, 1, 5);
        i = 0;
        goto c4;
b4:
        switch (*(u32 *)(G40.p + G40.p[0x1715] * 0x30 + i * 4 + 0x33c)) {
        case 0:
            break;
        case 1:
            ka = Shop_GetRecipeSlotIndicatorGroup(j, i) - 1;
            if (buf[ka] != 1) {
                if (buf[ka] != 0) break;
            }
            buf[ka] = 2;
            break;
        case 2:
            kb = Shop_GetRecipeSlotIndicatorGroup(j, i);
            if (B.f13 == kb) {
                mb = kb - 1;
                buf[mb] = 4;
            } else {
                mb = kb - 1;
                buf[mb] = 3;
            }
            break;
        case 3:
            kc = Shop_GetRecipeSlotIndicatorGroup(j, i) - 1;
            if (buf[kc] == 1) {
                buf[kc] = 0;
            }
            break;
        }
        i++;
c4:
        if (i < 10) goto b4;
        i = 0;
        goto c5;
b5:
        j = 0;
        switch (buf[i]) {
        default:
            t = 4;
            break;
        case 1:
            t = 5;
            break;
        case 2:
            t = 2;
            break;
        case 3:
            t = 1;
            break;
        case 4:
            G40.f10++;
            if (G40.f10 >= 4) {
                G40.f10 = 0;
            }
            if (G40.f10 / 2 > 0) {
                t = 3;
            } else {
                t = 1;
            }
            j = -3;
            MenuGraphics_DrawSubSpriteRange(&TAB[14], i, i, 0x80, 0x5d, 1, 0, -1);
            break;
        }
        MenuGraphics_DrawSubSprites(-1, &TAB[t], (s16)(C[13] - i * C[15]), (s16)(j + (C[14] + B.f48)), 1, 0, -1, 0);
        i++;
c5:
        if (i < 5) goto b5;
        ((volatile u8 *)((u32 *)TAB)[13])[0x5d] = B.f4c;
        MenuGraphics_DrawSubSprites(-1, &TAB[6], 0x80, (s16)(B.f48 + 0x60), 3, 0, -1, 0);
        MenuGraphics_DrawSubSprites(-1, &TAB[14], 0x80, (s16)(B.f48 + 0x60), 2, 0, -1, 0);
    }
    if (B.f8 != 0) {
        MenuGraphics_DrawSubSprites(-1, &TAB[B.f15 / 12 + 0x29], 0x80, 0x60, 3, 0, -1, 0);
    }
    MenuGraphics_QueueSubOam();
}
