#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct { u8 b0; u8 b1; u16 h2; u16 h4; u8 pad6[0xa]; u32 *f10; u32 f14; u32 *f18; s32 f1c; u8 pad20[0x78]; s8 b98; } G;
typedef struct { s32 f0; u8 pad4[4]; s32 f8; s16 fc; s16 fe; } S;
typedef struct { u8 pad[0xc]; u8 *f0c; } T;
typedef struct { u8 b0; } P0;
typedef struct { u8 pad0[4]; u16 h4; u8 pad6; u8 b7; u8 b8; u8 b9; u8 ba; u8 bb; } E;

extern G gItemInfoState[];
extern S gItemInfoDetailPanel[];
extern T gItemInfoSpriteLoad;
extern s16 data_02132c14[];
extern s8 data_0211e87c[];
extern s16 data_02132c76[];
extern s16 data_02132c8a[];

extern void SubOam_ClearRange(s32 a, s32 b);
extern s32 MenuGraphics_DrawSubSprites(s32 a, void *p, s32 x, s32 y, s32 e, s32 f, s32 g, s32 h);
extern void MenuGraphics_DrawSubSpriteRange(void *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void MenuGraphics_QueueSubOam(void);
extern u32 func_020bc1e8(u32 o);
extern u32 ItemAbility_BuildLearningRows(u32 o, u32 h, u32 c, void *out);
extern u32 ItemInfo_GetAbilityIconIndex(u32 a);
extern void ItemInfo_UploadAbilityProgressBar(u8 a, u32 b, u16 c);
extern void ItemInfo_UploadJobLabel(u8 a, u32 b);
extern s32 AbilityProgress_GetDisplayValue(u32 a);
extern void ItemInfo_DrawNumber(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern u32 Unit_GetProperty(u32 o, u32 i);
extern s32 _s32_div_f(s32 a, s32 b);

void ItemInfo_DrawSprites(u32 a)
{
    u8 buf[0x24];
    s32 n;
    s32 v1, v2;
    s16 x, y;
    void *p;
    s32 i;
    u32 k;
    u32 q;
    if (a != 0) SubOam_ClearRange(gItemInfoState[0].b98, -1);
    switch (gItemInfoDetailPanel[0].f0) {
    case 0:
        break;
    case 1: {
        s32 rr;
        rr = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 8, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 2, 0, -1, 0);
        v1 = (s16)(gItemInfoDetailPanel[0].fc + data_02132c14[0x54 / 2]);
        gItemInfoState[0].b98 = rr;
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x56 / 2]), 1, 0, -1, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x58 / 2]), 1, 0, -1, 0);
        if (func_020bc1e8(gItemInfoState[0].f14) != 0) {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0xd0, v1, (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0xd8, v1, (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x5c / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0xe0, v1, (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x5e / 2]), 1, 0, -1, 0);
        } else {
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0xd8, v1, (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x5a / 2]), 1, 0, -1, 0);
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0xe0, v1, (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x5c / 2]), 1, 0, -1, 0);
        }
        {
            s32 kk = data_0211e87c[0xc];
            if (kk < 0) break;
            if (gItemInfoDetailPanel[0].f8 != 2) break;
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x1f0, 0x80, (s16)(kk * 16 + 0x60), 0, 0, -1, 0);
        }
        break;
    }
    case 4: {
        s32 kk;
        gItemInfoState[0].b98 = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x170, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 2, 0, -1, 0);
        switch (gItemInfoState[0].f1c) {
        case 0x60:
        case 0x61:
        case 0x62:
        default: kk = 1; break;
        case 0x63: kk = 2; break;
        case 0x64: kk = 3; break;
        }
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + (kk + 0x19) * 8, (s16)(gItemInfoDetailPanel[0].fc + data_02132c14[0x98 / 2]), (s16)(gItemInfoDetailPanel[0].fe + data_02132c14[0x9a / 2]), 1, 0, -1, 0);
        if (gItemInfoState[0].f10 == 0 || gItemInfoState[0].f18 == 0) break;
        i = 0;
        goto c4;
    b4:
        {
            p = (void *)gItemInfoState[0].f10[gItemInfoState[0].b0 * 6 + i];
            q = gItemInfoState[0].f18[gItemInfoState[0].b0 * 6 + i];
            if (i >= 6) goto after;
            if (p == 0) goto n4;
            if (((P0 *)p)->b0 & 0x80) {
                MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.f0c + (i + 0x2f) * 8, 0, 1, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 1, 0, -1);
                goto n4;
            }
            MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.f0c + (i + 0x2f) * 8, 5, -1, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 1, 0, -1);
            ItemInfo_UploadAbilityProgressBar(i, ((P0 *)p)->b0, q);
            switch (i) {
            case 0: x = data_02132c14[0x7c / 2]; y = data_02132c14[0x80 / 2]; break;
            case 1: x = data_02132c14[0x7e / 2]; y = data_02132c14[0x80 / 2]; break;
            case 2: x = data_02132c14[0x7c / 2]; y = data_02132c14[0x82 / 2]; break;
            case 3: x = data_02132c14[0x7e / 2]; y = data_02132c14[0x82 / 2]; break;
            case 4: x = data_02132c14[0x7c / 2]; y = data_02132c14[0x84 / 2]; break;
            case 5: x = data_02132c14[0x7e / 2]; y = data_02132c14[0x84 / 2]; break;
            }
            ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(q), 3, (s16)(gItemInfoDetailPanel[0].fc + x), (s16)(gItemInfoDetailPanel[0].fe + y), data_02132c14[0xc / 2], 0, 0, -1, 0, 0);
        }
    n4:
        i++;
    c4:
        if (i < gItemInfoState[0].h2) goto b4;
    after:
        if (gItemInfoState[0].b1 > 1)
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x1e0, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 1, 0, -1, 0);
        break;
    }
    case 2:
    case 3: {
        n = ItemAbility_BuildLearningRows(gItemInfoState[0].f14, gItemInfoState[0].h4, 3, buf);
        gItemInfoState[0].b98 = MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x10, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 2, 0, -1, 0);
        i = 0;
        goto c3;
    b3:
        {
            p = buf + i * 12;
            k = ItemInfo_GetAbilityIconIndex(((E *)p)->h4);
            if (((E *)p)->b7 == 0) {
                if (((E *)p)->bb & 0x80) {
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.f0c + (i + 0x26) * 8, 0, 1, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 1, 0, -1);
                } else {
                    ItemInfo_UploadJobLabel(i, ((E *)p)->b9);
                    MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.f0c + (i + 0x26) * 8, 5, 6, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 1, 0, -1);
                    if (((E *)p)->b8 != 0) {
                        MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.f0c + (i + 0x26) * 8, 7, -1, gItemInfoDetailPanel[0].fc, gItemInfoDetailPanel[0].fe, 1, 0, -1);
                        ItemInfo_UploadAbilityProgressBar(i, ((E *)p)->bb, ((E *)p)->ba);
                        ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(((E *)p)->ba), 3, (s16)(gItemInfoDetailPanel[0].fc + data_02132c14[0x60 / 2]), (s16)(gItemInfoDetailPanel[0].fe + data_02132c76[i]), data_02132c14[0xc / 2], 0, 0, -1, 0, 0);
                    }
                }
            }
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + (k + 0x19) * 8, (s16)(gItemInfoDetailPanel[0].fc + data_02132c14[0x74 / 2]), (s16)(gItemInfoDetailPanel[0].fe + data_02132c8a[i]), 1, 0, -1, 0);
        }
        i++;
    c3:
        if (i < n) goto b3;
        break;
    }
    }
    {
        v1 = Unit_GetProperty(gItemInfoState[0].f14, 0x1d);
        v1 = (s16)v1;
        ItemInfo_DrawNumber(0, v1, 3, data_02132c14[0x1a / 2], data_02132c14[0x1c / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 1);
        v2 = Unit_GetProperty(gItemInfoState[0].f14, 0x1e);
        v2 = (s16)v2;
        ItemInfo_DrawNumber(0, v2, 3, data_02132c14[0x1e / 2], data_02132c14[0x20 / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 1);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x158, (s16)(_s32_div_f((s16)v1 * 0x2c, v2) + 0x54), 0x60, 3, 0, -1, 0);
        v1 = Unit_GetProperty(gItemInfoState[0].f14, 0x1f);
        v1 = (s16)v1;
        ItemInfo_DrawNumber(0, v1, 3, data_02132c14[0x22 / 2], data_02132c14[0x24 / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 0);
        v2 = Unit_GetProperty(gItemInfoState[0].f14, 0x20);
        v2 = (s16)v2;
        ItemInfo_DrawNumber(0, v2, 3, data_02132c14[0x26 / 2], data_02132c14[0x28 / 2], data_02132c14[8 / 2], 0, 0, -1, 2, 0);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x160, (s16)(_s32_div_f((s16)v1 * 0x2c, v2) + 0x54), 0x60, 3, 0, -1, 0);
    }
    if (a != 0) MenuGraphics_QueueSubOam();
}
