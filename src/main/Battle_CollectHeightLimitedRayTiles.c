#include "types.h"
typedef struct { u8 x, y; } P;
extern s32 Map_GetTileInfo(void *out, u8 x, u8 y);
extern void Map_GetTileDimensions(u8 *w, u8 *h);
extern s32 Map_GetTileHeightForMovementProfile(void *p, void *buf);
extern s32 Map_GetSurfaceHeightAtWorldPosition(s16 x, s16 y);
extern s32 abs(s32 x);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *p);
#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 Battle_CollectHeightLimitedRayTiles(P *out, void *handle, u8 x, u8 y, s8 dx, s8 dy, s32 range, s32 flag) {
    struct { u8 hh, ww; u8 pad[2]; u8 buf[12]; } L;
    s32 ok;
    s32 res;
    s32 fl;
    s32 cnt;
    s32 i;
    s32 ddy;
    s32 ar;
    s32 v;
    s32 x2;
    s32 ddx;
    s32 y2;
    if (Map_GetTileInfo(L.buf, x, y) == 0) return 0;
    Map_GetTileDimensions(&L.ww, &L.hh);
    v = Map_GetTileHeightForMovementProfile(handle, L.buf);
    ddx = dx;
    ddy = dy;
    cnt = 0;
    i = 1;
    fl = flag;
    goto cond;
body:
    x2 = x + ddx * i;
    y2 = ddy * i + y;
    if (x2 < 0 || y2 < 0 || x2 >= L.ww || y2 >= L.hh) goto done;
    if (Map_GetTileInfo(L.buf, x2, y2) == 0) goto next;
    if (fl != 0) {
        res = Map_GetSurfaceHeightAtWorldPosition(x2 * 32 + 16, y2 * 32 + 16);
        ok = res <= v;
    } else {
        res = Map_GetSurfaceHeightAtWorldPosition(x2 * 32 + 16, y2 * 32 + 16);
        ok = res >= v;
    }
    ar = abs(res);
    if (ok) {
        if (abs(ar - v) > ((range - i + 2) << 4)) goto done;
    } else {
        if (abs(v - ar) > ((range - i + 3) << 4)) goto next;
    }
    if (Battle_IsTileInfoAllowedForCollection(L.buf)) {
        if (out != 0) {
            out[cnt].x = x2;
            out[cnt].y = y2;
        }
        cnt++;
    }
next:
    i++;
cond:
    if (i <= range) goto body;
done:
    return cnt;
}
