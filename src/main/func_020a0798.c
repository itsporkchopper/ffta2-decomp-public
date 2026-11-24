#include "types.h"
extern u8 gMapCursorCoreState[];
extern void func_020904b4(s32 a);
void func_020a0798(u32 v) {
    gMapCursorCoreState[0] = v;
    if (v == 0 || v == 3) {
        func_020904b4(0);
    } else {
        func_020904b4(1);
    }
}
