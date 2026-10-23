#include "types.h"
extern BOOL func_02048bb4(s32 a);
extern BOOL func_020635d0(s32 a, s32 b);
BOOL func_02045c74(s32 a, s32 b, s32 c) {
    if (func_02048bb4(c) == 0) return 0;
    if (b == 0x31f) {
        if (func_020635d0(a, 0x33) != 0) return 1;
    }
    return 0;
}
