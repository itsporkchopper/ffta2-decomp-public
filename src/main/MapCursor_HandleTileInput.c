#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
typedef struct { u32 b0 : 1; } BF;
extern BF *func_020a0c74(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 func_020ca90c(s32 a, u32 b, u32 c);
extern void MapCursor_GetScreenPosition(s16 *x, s16 *y);
extern s32 MapCursor_IsTileSelectable(u32 x, u32 y);
extern void Touch_SuppressRelease(void);
extern void Sound_PlayMenuEffect(s32 a);
extern void Map_SetCursorTile(u32 a, u32 b);
static inline s32 inrect(s32 px, s32 py, s32 ry, s32 rx, s32 rw, s32 rh) {
    s32 r = rx + rw;
    s32 b = ry + rh;
    if (px < rx || px > r) return 0;
    if (py < ry || py > b) return 0;
    return 1;
}
void MapCursor_HandleTileInput(u8 *self, u16 k1, u16 k2, s32 x0) {
    s32 ox;
    s32 oy;
    s32 minx;
    s32 miny;
    enum { SEARCH_W23_MIN = (-2147483647 - 1), SEARCH_W23_MAX = 2147483647 } x;
    enum { SEARCH_W24_MIN = (-2147483647 - 1), SEARCH_W24_MAX = 2147483647 } y;
    u8 *sf;
    s32 maxx;
    s32 maxy;
    s32 found;
    s32 f;
    u8 kb;
    u8 kc;
    u8 kd;
    u8 ka;
    s16 hx;
    s16 hy;
    u8 tb[2];
    s32 (*cb)(void);
    u32 bit;
    s32 lim;
    sf = self;

    f = 0;
    bit = func_020a0c74()->b0;
    ox = (s8)sf[6];
    oy = (s8)sf[8];
    minx = sf[0x12];
    maxx = sf[0x14];
    maxy = sf[0x15];
    miny = sf[0x13];
    switch (bit) {
    case 0:
        kb = 0x10; kc = 0x80; ka = 0x20; kd = 0x40;
        break;
    case 1:
        kb = 0x80; kc = 0x20; ka = 0x40; kd = 0x10;
        break;
    }
    if ((x0 & 0xc) && Touch_GetPos(&tb[1], &tb[0]) != 0 && func_020ca90c(0, tb[1], tb[0]) == 0) {
        s32 inside;
        MapCursor_GetScreenPosition(&hx, &hy);
        inside = inrect(tb[1], tb[0], hy - 8, hx - 0x10, 0x20, 0x10);
        if (!inside) {
            if (tb[1] > hx) {
                if (tb[0] > hy) {
                    if (x0 & 8) k1 = kb;
                    if (x0 & 4) k2 = kb;
                } else {
                    if (x0 & 8) k1 = kd;
                    if (x0 & 4) k2 = kd;
                }
            } else {
                if (tb[0] > hy) {
                    if (x0 & 8) k1 = kc;
                    if (x0 & 4) k2 = kc;
                } else {
                    if (x0 & 8) k1 = ka;
                    if (x0 & 4) k2 = ka;
                }
            }
            f = 1;
        }
    }
    x = ox;
    y = oy;
    if (k1 & ka) {
        if (sf[5] != 0 && (k2 & ka)) {
            cb = *(s32 (**)(void))(sf + 0x18);
            if (cb != 0) { if (cb() == 0) return; }
            found = 0;
            goto c1;
        b1:
            x--;
            if (MapCursor_IsTileSelectable(x, oy) != 0) { found = 1; x = ox; goto e1; }
        c1:
            if (x > minx) goto b1;
        e1:
            if (found == 0) x = maxx;
        }
        goto c2;
    b2:
        x--;
        if (MapCursor_IsTileSelectable(x, oy) != 0) { ox = x; goto done_x; }
    c2:
        if (x > minx) goto b2;
        x = x; goto done_x;
    } else if (k1 & kb) {
        if (sf[5] != 0 && (k2 & kb)) {
            cb = *(s32 (**)(void))(sf + 0x18);
            if (cb != 0) { if (cb() == 0) return; }
            found = 0;
            lim = maxx - 1;
            goto c3;
        b3:
            x++;
            if (MapCursor_IsTileSelectable(x, oy) != 0) { found = 1; x = ox; goto e3; }
        c3:
            if (lim > x) goto b3;
        e3:
            if (found == 0) x = minx - 1;
        }
        minx = maxx - 1;
        goto c4;
    b4:
        x++;
        if (MapCursor_IsTileSelectable(x, oy) != 0) { ox = x; goto done_x; }
    c4:
        if (minx > x) goto b4;
        x = x; goto done_x;
    }
done_x:
    if (k1 & kc) {
        if (sf[5] != 0 && (k2 & kc)) {
            cb = *(s32 (**)(void))(sf + 0x18);
            if (cb != 0) { if (cb() == 0) return; }
            found = 0;
            goto c5;
        b5:
            y++;
            if (MapCursor_IsTileSelectable(ox, y) != 0) { found = 1; y = oy; goto e5; }
        c5:
            if (maxy - 1 > y) goto b5;
        e5:
            if (found == 0) y = miny - 1;
        }
        minx = maxy - 1;
        goto c6;
    b6:
        y++;
        if (MapCursor_IsTileSelectable(ox, y) != 0) { oy = y; goto done_y; }
    c6:
        if (minx > y) goto b6;
        x = x; goto done_y;
    } else if (k1 & kd) {
        if (sf[5] != 0 && (k2 & kd)) {
            cb = *(s32 (**)(void))(sf + 0x18);
            if (cb != 0) { if (cb() == 0) return; }
            found = 0;
            goto c7;
        b7:
            y--;
            if (MapCursor_IsTileSelectable(ox, y) != 0) { found = 1; y = oy; goto e7; }
        c7:
            if (y > miny) goto b7;
        e7:
            if (found == 0) y = maxy;
        }
        goto c8;
    b8:
        y--;
        if (MapCursor_IsTileSelectable(ox, y) != 0) { oy = y; goto done_y; }
    c8:
        if (y > miny) goto b8;
        x = x; goto done_y;
    }
done_y:
    if ((s8)sf[6] != ox || (s8)sf[8] != oy) {
        if (f != 0) Touch_SuppressRelease();
        Sound_PlayMenuEffect(6);
    }
    sf[6] = ox;
    sf[8] = oy;
    Map_SetCursorTile(sf[6], oy & 0xff);
}
