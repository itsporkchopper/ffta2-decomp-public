#include "types.h"

typedef struct {
    u8 pad0[4];
    void *w4;
} PartyMenuContextReleaseAccess;

extern PartyMenuContextReleaseAccess *gPartyMenu;
extern s32 func_0208ac10(void);
extern void Mem_Free(void *);

void PartyMenu_FreeContext(void) {
    if (gPartyMenu == 0) return;
    if (func_0208ac10() == 3 || func_0208ac10() == 6) {
        Mem_Free(gPartyMenu->w4);
        gPartyMenu->w4 = 0;
    }
    Mem_Free(gPartyMenu);
    gPartyMenu = 0;
}
