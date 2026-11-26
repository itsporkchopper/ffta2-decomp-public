#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; } gItemInfoState;
extern struct { s16 h[0x60]; } data_02132c14;
typedef struct { u16 a, b; u8 c, d; u8 e[2]; } E8;
extern struct { u8 pad[0xc]; E8 *fc; } gItemInfoSpriteLoad;
extern u32 gItemInfoDetailTextHandles[];
extern u16 gItemInfoDetailCachedMessageIds[];
extern s16 data_02132cbe[];
extern s16 data_02132cc6[];
extern s16 data_02132cb6[];
typedef struct { u8 pad[4]; u16 h4; u8 p6; u8 b7; u8 p8; u8 b9; u8 ba; u8 pb; } E12;

extern u8 *ItemData_GetRecord(u32 a);
extern void SubOam_ClearRange(s32 a, s32 b);
extern void ItemInfo_DrawNumber(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern s32 SaveData_GetByteVariable(s32 a);
extern u32 ItemAbility_BuildLearningRows(s32 a, u32 b, s32 c, void *out);
extern u32 ItemInfo_GetAbilityIconIndex(u32 a);
extern void MenuGraphics_DrawSubSpriteRange(void *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void ItemInfo_UploadJobLabel(u32 a, u32 b);
extern s32 AbilityProgress_GetDisplayValue(u32 a);
extern void MenuGraphics_DrawSubSprites(s32 a, void *p, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void MenuText_UpdateCachedMessage(void *p, u32 v, s32 a, s32 b, s32 c, void *q, s32 d);
extern void MenuText_ClearCachedMessage(void *p, void *q);
extern void MenuGraphics_QueueSubOam(void);

#define C(o) data_02132c14.h[(o) / 2]

void ItemInfo_DrawItemStats(void)
{
    E12 e[3];
    u8 *p = 0;
    s32 v;
    u32 ok;
    s32 i;
    u16 *w;
    E12 *q;
    u32 r8;
    u32 n;
    if (gItemInfoState.h4 == 0) goto z;
    if (gItemInfoState.h4 < 0x19c) {
        ok = 1;
        goto t;
    }
z:
    ok = 0;
t:
    if (ok != 0) {
        p = ItemData_GetRecord(gItemInfoState.h4);
    }
    SubOam_ClearRange(0, -1);
    if (p != 0 && gItemInfoState.h4 != 0) {
        if (p[0x19] != 0) {
            ItemInfo_DrawNumber(0, p[0x19], 3, (s16)(C(0x2a) + C(0x2c)), C(0x2e), C(0xa), 0, 1, -1, 0, 0);
        }
        if (p[0x1a] != 0) {
            ItemInfo_DrawNumber(0, p[0x1a], 3, (s16)(C(0x2a) + C(0x2c)), C(0x30), C(0xa), 0, 1, -1, 0, 0);
        }
        if (p[0x18] != 0) {
            ItemInfo_DrawNumber(0, p[0x18], 3, (s16)(C(0x2a) + C(0x2c)), C(0x32), C(0xa), 0, 1, -1, 0, 0);
        }
        if (p[0x17] != 0) {
            ItemInfo_DrawNumber(0, p[0x17], 3, (s16)(C(0x2a) + C(0x2c)), C(0x34), C(0xa), 0, 1, -1, 0, 0);
        }
        v = p[0x13];
        if (gItemInfoState.h4 == 0x3f) {
            v = (s16)(v + SaveData_GetByteVariable(5));
        }
        if (v > 0) {
            ItemInfo_DrawNumber(0, v, 3, (s16)(C(0x2a) + C(0x2c)), C(0x36), C(0xa), 0, 1, -1, 0, 0);
        }
        v = p[0x14];
        if (gItemInfoState.h4 == 0x152) {
            v = (s16)(v + SaveData_GetByteVariable(6));
        }
        if (v > 0) {
            ItemInfo_DrawNumber(0, v, 3, (s16)(C(0x2a) + C(0x2c)), C(0x38), C(0xa), 0, 1, -1, 0, 0);
        }
        if (p[0x15] != 0) {
            ItemInfo_DrawNumber(0, p[0x15], 3, (s16)(C(0x2a) + C(0x2c)), C(0x3a), C(0xa), 0, 1, -1, 0, 0);
        }
        if (p[0x16] != 0) {
            ItemInfo_DrawNumber(0, p[0x16], 3, (s16)(C(0x2a) + C(0x2c)), C(0x3c), C(0xa), 0, 1, -1, 0, 0);
        }
    }
    n = ItemAbility_BuildLearningRows(0, gItemInfoState.h4, 3, e);
    w = gItemInfoDetailCachedMessageIds;
    i = 0;
    goto cond1;
body1:
    {
        q = &e[i];
        r8 = ItemInfo_GetAbilityIconIndex(q->h4);
        if (q->b7 == 0) {
            MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.fc + (i + 0x37), 3, -1, 0x80, 0x60, 2, 0, -1);
            ItemInfo_UploadJobLabel((u8)i, q->b9);
            ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(q->ba), 3, C(0xa8), data_02132cbe[i], C(0xc), 0, 0, -1, 2, 0);
        }
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.fc + (r8 + 0x19), C(0xb0), data_02132cc6[i], 2, 0, -1, 0);
    }
    i++;
cond1:
    if (i < (s32)n) goto body1;
    i = 0;
    goto cond2;
body2:
    {
        q = &e[i];
        if (i < (s32)n) {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[i + 1], (u16)(q->h4 + 0xbb8), C(0xa0), data_02132cb6[i], 1, w + (i + 1), 0);
        } else {
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[i + 1], w + (i + 1));
        }
    }
    i++;
cond2:
    if (i < 3) goto body2;
    MenuGraphics_QueueSubOam();
}
