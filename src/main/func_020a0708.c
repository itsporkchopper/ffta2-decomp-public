#include "types.h"
typedef struct { u8 state, cnt, f2, f3, f4, f5; u8 x; u8 f7; u8 y; u8 pad[15]; s32 (*cb)(void); } D14;
extern D14 data_0212f014;
extern void func_0208a5f0(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void Map_GetViewPosition(s16 *x, s16 *y);
void func_020a0708(s16 *px, s16 *py) {
    s16 a, b, c, x, y;
    func_0208a5f0(&a, &b, &c, data_0212f014.x, data_0212f014.y);
    Map_GetViewPosition(&x, &y);
    a = a - x;
    b = b - y;
    if (px != 0) *px = a;
    if (py != 0) *py = b;
}
