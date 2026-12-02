#include "types.h"
void MI_SetWramBank(u8 wramControl) {
    *(vu8 *)0x4000247 = wramControl;
}
