#include "types.h"
extern u32 data_0212f054[];
extern u32 data_0212f098[];
extern void Mem_FreeThunk(u32);
void func_020a0e28(void) {
    u8 i = 0;
    goto cond;
body:
    if (data_0212f054[i] != 0) {
        Mem_FreeThunk(data_0212f054[i]);
        data_0212f054[i] = 0;
        data_0212f098[i] = 0;
    }
    i++;
cond:
    if (i < 0x11) goto body;
}
