#include "types.h"
extern void func_020bd2fc(s32 a);
s32 EventScript_OpAddClampedSavedValue(void *s, u8 *a) { func_020bd2fc((s16)(a[2] | (a[3] << 8))); return 0x10; }
