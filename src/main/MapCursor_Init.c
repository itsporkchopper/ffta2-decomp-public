#include "types.h"
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_020a0798(void);
extern void MapCursor_SetSuspended(s32 a);
void MapCursor_Init(u8 *self) {
    MI_CpuFill8(self, 0, 0x1c);
    self[2] = 8;
    self[4] = 1;
    self[5] = 0;
    *(s32 *)(self + 0x18) = 0;
    func_020a0798();
    MapCursor_SetSuspended(1);
}
