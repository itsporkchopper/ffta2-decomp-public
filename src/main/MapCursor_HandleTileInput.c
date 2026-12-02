#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "save_data.h"
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_HasOtherHitAt(s32 self, u32 x, u32 y);
extern void MapCursor_GetScreenPosition(s16 *x, s16 *y);
extern s32 MapCursor_IsTileSelectable(u32 x, u32 y);
extern void Touch_SuppressRelease(void);
extern void Sound_PlayMenuEffect(s32 effectId);
extern void Map_SetCursorTile(u32 tileX, u32 tileY);
static inline s32 inrect(s32 px, s32 py, s32 ry, s32 rx, s32 rw, s32 rh) {
    s32 right = rx + rw;
    s32 bottom = ry + rh;
    if (px < rx || px > right) return 0;
    if (py < ry || py > bottom) return 0;
    return 1;
}
void MapCursor_HandleTileInput(u8 *cursor, u16 repeatKeys, u16 pressedKeys, s32 touchFlags) {
    s32 tileX;
    s32 tileY;
    s32 minx;
    s32 minTileY;
    enum { SEARCH_W23_MIN = (-2147483647 - 1), SEARCH_W23_MAX = 2147483647 } scanTileX;
    enum { SEARCH_W24_MIN = (-2147483647 - 1), SEARCH_W24_MAX = 2147483647 } scanTileY;
    u8 *cursorBytes;
    s32 maxTileX;
    s32 maxTileY;
    s32 found;
    s32 fromTouch;
    u8 positiveXKey;
    u8 positiveYKey;
    u8 negativeYKey;
    u8 negativeXKey;
    s16 cursorScreenX;
    s16 cursorScreenY;
    u8 touchPosition[2];
    s32 (*moveCallback)(void);
    u32 alternateKeyMapping;
    s32 scanLimit;
    cursorBytes = cursor;

    fromTouch = 0;
    alternateKeyMapping = SaveData_GetMenuOptionFlags()->alternateDirectionKeyMapping;
    tileX = (s8)cursorBytes[6];
    tileY = (s8)cursorBytes[8];
    minx = cursorBytes[0x12];
    maxTileX = cursorBytes[0x14];
    maxTileY = cursorBytes[0x15];
    minTileY = cursorBytes[0x13];
    switch (alternateKeyMapping) {
    case 0:
        positiveXKey = 0x10; positiveYKey = 0x80; negativeXKey = 0x20; negativeYKey = 0x40;
        break;
    case 1:
        positiveXKey = 0x80; positiveYKey = 0x20; negativeXKey = 0x40; negativeYKey = 0x10;
        break;
    }
    if ((touchFlags & 0xc) && Touch_GetPos(&touchPosition[1], &touchPosition[0]) != 0 && HitRects_HasOtherHitAt(0, touchPosition[1], touchPosition[0]) == 0) {
        s32 inside;
        MapCursor_GetScreenPosition(&cursorScreenX, &cursorScreenY);
        inside = inrect(touchPosition[1], touchPosition[0], cursorScreenY - 8, cursorScreenX - 0x10, 0x20, 0x10);
        if (!inside) {
            if (touchPosition[1] > cursorScreenX) {
                if (touchPosition[0] > cursorScreenY) {
                    if (touchFlags & 8) repeatKeys = positiveXKey;
                    if (touchFlags & 4) pressedKeys = positiveXKey;
                } else {
                    if (touchFlags & 8) repeatKeys = negativeYKey;
                    if (touchFlags & 4) pressedKeys = negativeYKey;
                }
            } else {
                if (touchPosition[0] > cursorScreenY) {
                    if (touchFlags & 8) repeatKeys = positiveYKey;
                    if (touchFlags & 4) pressedKeys = positiveYKey;
                } else {
                    if (touchFlags & 8) repeatKeys = negativeXKey;
                    if (touchFlags & 4) pressedKeys = negativeXKey;
                }
            }
            fromTouch = 1;
        }
    }
    scanTileX = tileX;
    scanTileY = tileY;
    if (repeatKeys & negativeXKey) {
        if (cursorBytes[5] != 0 && (pressedKeys & negativeXKey)) {
            moveCallback = *(s32 (**)(void))(cursorBytes + 0x18);
            if (moveCallback != 0) { if (moveCallback() == 0) return; }
            found = 0;
            goto c1;
        b1:
            scanTileX--;
            if (MapCursor_IsTileSelectable(scanTileX, tileY) != 0) { found = 1; scanTileX = tileX; goto e1; }
        c1:
            if (scanTileX > minx) goto b1;
        e1:
            if (found == 0) scanTileX = maxTileX;
        }
        goto c2;
    b2:
        scanTileX--;
        if (MapCursor_IsTileSelectable(scanTileX, tileY) != 0) { tileX = scanTileX; goto done_x; }
    c2:
        if (scanTileX > minx) goto b2;
        scanTileX = scanTileX; goto done_x;
    } else if (repeatKeys & positiveXKey) {
        if (cursorBytes[5] != 0 && (pressedKeys & positiveXKey)) {
            moveCallback = *(s32 (**)(void))(cursorBytes + 0x18);
            if (moveCallback != 0) { if (moveCallback() == 0) return; }
            found = 0;
            scanLimit = maxTileX - 1;
            goto c3;
        b3:
            scanTileX++;
            if (MapCursor_IsTileSelectable(scanTileX, tileY) != 0) { found = 1; scanTileX = tileX; goto e3; }
        c3:
            if (scanLimit > scanTileX) goto b3;
        e3:
            if (found == 0) scanTileX = minx - 1;
        }
        minx = maxTileX - 1;
        goto c4;
    b4:
        scanTileX++;
        if (MapCursor_IsTileSelectable(scanTileX, tileY) != 0) { tileX = scanTileX; goto done_x; }
    c4:
        if (minx > scanTileX) goto b4;
        scanTileX = scanTileX; goto done_x;
    }
done_x:
    if (repeatKeys & positiveYKey) {
        if (cursorBytes[5] != 0 && (pressedKeys & positiveYKey)) {
            moveCallback = *(s32 (**)(void))(cursorBytes + 0x18);
            if (moveCallback != 0) { if (moveCallback() == 0) return; }
            found = 0;
            goto c5;
        b5:
            scanTileY++;
            if (MapCursor_IsTileSelectable(tileX, scanTileY) != 0) { found = 1; scanTileY = tileY; goto e5; }
        c5:
            if (maxTileY - 1 > scanTileY) goto b5;
        e5:
            if (found == 0) scanTileY = minTileY - 1;
        }
        minx = maxTileY - 1;
        goto c6;
    b6:
        scanTileY++;
        if (MapCursor_IsTileSelectable(tileX, scanTileY) != 0) { tileY = scanTileY; goto done_y; }
    c6:
        if (minx > scanTileY) goto b6;
        scanTileX = scanTileX; goto done_y;
    } else if (repeatKeys & negativeYKey) {
        if (cursorBytes[5] != 0 && (pressedKeys & negativeYKey)) {
            moveCallback = *(s32 (**)(void))(cursorBytes + 0x18);
            if (moveCallback != 0) { if (moveCallback() == 0) return; }
            found = 0;
            goto c7;
        b7:
            scanTileY--;
            if (MapCursor_IsTileSelectable(tileX, scanTileY) != 0) { found = 1; scanTileY = tileY; goto e7; }
        c7:
            if (scanTileY > minTileY) goto b7;
        e7:
            if (found == 0) scanTileY = maxTileY;
        }
        goto c8;
    b8:
        scanTileY--;
        if (MapCursor_IsTileSelectable(tileX, scanTileY) != 0) { tileY = scanTileY; goto done_y; }
    c8:
        if (scanTileY > minTileY) goto b8;
        scanTileX = scanTileX; goto done_y;
    }
done_y:
    if ((s8)cursorBytes[6] != tileX || (s8)cursorBytes[8] != tileY) {
        if (fromTouch != 0) Touch_SuppressRelease();
        Sound_PlayMenuEffect(6);
    }
    cursorBytes[6] = tileX;
    cursorBytes[8] = tileY;
    Map_SetCursorTile(cursorBytes[6], tileY & 0xff);
}
