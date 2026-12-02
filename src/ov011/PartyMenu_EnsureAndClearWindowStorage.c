#include "party_menu.h"

extern s32 PartyMenu_GetEntryMode(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);

s32 PartyMenu_EnsureAndClearWindowStorage(PartyMenuListWindow *self, s32 n) {
    if (self->rowStorage == 0) {
        s32 t = 7;
        if (PartyMenu_GetEntryMode() == 7) {
            t = 5;
        }
        self->rowStorage = Mem_AllocFromHeap(t, n >= 0 ? n : -n, 2, 0);
    }
    MI_CpuFill8(self->rowStorage, 0, n);
    return 0;
}
