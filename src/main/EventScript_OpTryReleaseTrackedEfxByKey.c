#include "types.h"
extern s32 func_02091608(void);
extern void func_020263d8(u32 a);
s32 EventScript_OpTryReleaseTrackedEfxByKey(void *s, u8 *a) {
    if (func_02091608() == 0) return 0x10;
    func_020263d8(a[2]);
    return 0x10;
}
