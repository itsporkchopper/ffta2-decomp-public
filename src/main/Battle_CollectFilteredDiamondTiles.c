#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
typedef struct {
    u32 h;
    u8 x;
    u8 y;
    s16 s6;
    u8 r;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 w;
    u8 hh;
    s32 lim;
} S;
typedef struct { u8 x, y; } P;
extern void Map_GetTileDimensions(u8 *w, u8 *h);
extern s32 Map_GetTileInfo(void *out, s32 x, s32 y);
extern void *Unit_GetBattleSlotProperty(u32 h, s32 k);
extern s32 Map_GetTileHeightForMovementProfile(void *p, void *buf);
extern s32 Map_GetTileInfoSurfaceHeight(void *buf);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern BOOL Battle_IsDiamondTileCandidateAllowed(S *s, s16 x, s16 y);
s32 Battle_CollectFilteredDiamondTiles(P *out, s32 h, s32 range, s32 lim, s16 x, s16 y, u32 fa, u32 fb) {
    u8 buf[12];
    s32 x2;
    S s;
    u8 ww;
    s32 y2;
    s32 v;
    s32 cnt = 0;
    s32 r;
    u8 hh;
    s32 k;
    Map_GetTileDimensions(&ww, &hh);
    if (Map_GetTileInfo(buf, x, y) == 0) return cnt;
    if (h != 0) v = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(h, 0x45), buf);
    else v = Map_GetTileInfoSurfaceHeight(buf);
    MI_CpuFill8(&s, 0, 0x10);
    s.h = h;
    s.w = ww;
    s.x = x;
    s.f1 = (u8)fa;
    s.y = y;
    s.h = h;
    s.hh = hh;
    s.s6 = v;
    s.f0 = (u8)fb;
    s.r = range;
    s.lim = lim;
    if (Battle_IsDiamondTileCandidateAllowed(&s, x, y)) {
        if (out != 0) {
            out[cnt].x = x;
            out[cnt].y = y;
        }
        cnt++;
    }
    r = 1;
    goto oc;
ob:
        k = 0;
        goto c1;
    b1:
        x2 = x + (k - r);
        y2 = y - k;
        if (Battle_IsDiamondTileCandidateAllowed(&s, x2, y2)) {
            if (out != 0) { out[cnt].x = x2; out[cnt].y = y2; }
            cnt++;
        }
        k++;
    c1:
        if (k <= r) goto b1;
        k = 1;
        goto c2;
    b2:
        x2 = x + k;
        y2 = y + (k - r);
        if (Battle_IsDiamondTileCandidateAllowed(&s, x2, y2)) {
            if (out != 0) { out[cnt].x = x2; out[cnt].y = y2; }
            cnt++;
        }
        k++;
    c2:
        if (k <= r) goto b2;
        k = 1;
        goto c3;
    b3:
        x2 = x + (r - k);
        y2 = y + k;
        if (Battle_IsDiamondTileCandidateAllowed(&s, x2, y2)) {
            if (out != 0) { out[cnt].x = x2; out[cnt].y = y2; }
            cnt++;
        }
        k++;
    c3:
        if (k <= r) goto b3;
        k = 1;
        goto c4;
    b4:
        x2 = x - k;
        y2 = y + (r - k);
        if (Battle_IsDiamondTileCandidateAllowed(&s, x2, y2)) {
            if (out != 0) { out[cnt].x = x2; out[cnt].y = y2; }
            cnt++;
        }
        k++;
    c4:
        if (k < r) goto b4;
        r++;
oc:
    if (r <= range) goto ob;
    return cnt;
}
