#include "types.h"
extern void func_02090184(u8 *out);
extern void func_0208fb04(s16 *out);
extern s32 MapCursor_IsTileSelectable(u32 a, u32 b);
void MapCursor_InitForMap(u8 *self) {
    u8 r[4];
    s16 s[4];
    u32 x, y;
    func_02090184(r);
    self[0x12] = r[0];
    self[0x13] = r[1];
    self[0x14] = r[0] + r[2];
    self[0x15] = r[1] + r[3];
    func_0208fb04(s);
    *(s16 *)(self + 0xa) = s[0] - 0x70;
    *(s16 *)(self + 0xc) = s[1] - 0x60;
    *(s16 *)(self + 0xe) = s[2] - 0x90;
    *(s16 *)(self + 0x10) = s[3] - 0x70;
    y = self[0x12];
    goto ycond;
yb:
    x = self[0x13];
    goto xcond;
xb:
    if (MapCursor_IsTileSelectable(x, y) != 0) {
        self[6] = x;
        self[8] = y;
        return;
    }
    x = (u8)(x + 1);
xcond:
    if (x < self[0x14]) goto xb;
    y = (u8)(y + 1);
ycond:
    if (y < self[0x15]) goto yb;
}
