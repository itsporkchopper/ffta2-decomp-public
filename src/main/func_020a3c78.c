#include "types.h"
extern void func_0201f188(s32);
void func_020a3c78(s32 *o) {
    if (o[1] == 0) {
        return;
    }
    func_0201f188(o[1]);
    o[1] = 0;
}
