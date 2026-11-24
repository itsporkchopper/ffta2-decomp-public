#include "types.h"
extern void MI_SetWramBank(u32);
extern void MI_StopDma(u32);
void MI_Init(void) {
    MI_SetWramBank(3);
    MI_StopDma(0);
}
