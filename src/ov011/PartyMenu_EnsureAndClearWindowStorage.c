#include "types.h"

extern s32 PartyMenu_GetEntryMode(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);

s32 PartyMenu_EnsureAndClearWindowStorage(u8 *self, s32 n) {
    if (*(void **)(self + 0x218) == 0) {
        s32 t = 7;
        if (PartyMenu_GetEntryMode() == 7) {
            t = 5;
        }
        *(void **)(self + 0x218) = Mem_AllocFromHeap(t, n >= 0 ? n : -n, 2, 0);
    }
    MI_CpuFill8(*(void **)(self + 0x218), 0, n);
    return 0;
}
