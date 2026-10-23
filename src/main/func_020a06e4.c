#include "types.h"
typedef struct { u8 state, cnt, f2, f3, f4, f5; u8 x; u8 f7; u8 y; u8 pad[15]; s32 (*cb)(void); } D14;
extern D14 data_0212f014;
extern void func_020904ec(u32 a, u32 b);
void func_020a06e4(u32 a, u32 b) {
    data_0212f014.x = a;
    data_0212f014.y = b;
    func_020904ec(data_0212f014.x, b & 0xff);
}
