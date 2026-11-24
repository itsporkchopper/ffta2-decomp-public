#include "types.h"
extern s32 func_020a2d98(u32);
extern void Heap_FreeById(s32, s32 *);
void func_020a2f04(s32 *o, u32 k) {
    s32 r = func_020a2d98(k);
    if (o[0] == -1) {
        return;
    }
    Heap_FreeById(r, o);
    o[0] = -1;
}
