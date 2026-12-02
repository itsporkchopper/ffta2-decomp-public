#include "party_menu.h"

extern void Mem_Free(void *);

s32 PartyMenu_FreeWindowStorage(PartyMenuListWindow *self) {
    if (self->rowStorage != 0) {
        Mem_Free(self->rowStorage);
        self->rowStorage = 0;
    }
    return 0;
}
