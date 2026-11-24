#include "types.h"

extern s32 data_ov011_02143dfc;
extern void func_ov011_02143a50(void);
extern void *Task_Create(s32, void *, s32, s32);

void *func_ov011_02143b4c(void) {
    return Task_Create(data_ov011_02143dfc, func_ov011_02143a50, 0x2000, 0xa8);
}
