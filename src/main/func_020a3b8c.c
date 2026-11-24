#include "types.h"
extern s32 func_020a3b34(u8 *, s32);
extern void *UiTexture_FindByName(s32);
void *func_020a3b8c(u8 *o, s32 k) {
    if (k == 0xff) {
        return 0;
    }
    return UiTexture_FindByName(func_020a3b34(o, k) + 1);
}
