#include "types.h"
typedef struct { u8 state, cnt, f2, f3, f4, f5; s8 x; u8 f7; s8 y; u8 pad[15]; s32 (*cb)(void); } D14;
extern D14 data_0212f014;
extern void func_020904b4(s32 a);
void func_020a0670(s32 v) {
    u32 f = (v != 0);
    data_0212f014.f3 = f;
    if ((f & 0xff) == 0) return;
    func_020904b4(0);
}
