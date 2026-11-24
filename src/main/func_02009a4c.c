#include "types.h"
extern void MI_SetWramBank(u32);
extern void MI_StopDma(u32);
void func_02009a4c(void) {
    MI_SetWramBank(3);
    MI_StopDma(0);
}
