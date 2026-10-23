#include "types.h"
extern void func_0201ffe8(s32);
void func_020a3c1c(s32 *o) {
    if (*o == 0) {
        return;
    }
    func_0201ffe8(*o);
    *o = 0;
}
