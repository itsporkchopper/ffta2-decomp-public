#include "types.h"

typedef struct {
    u8 pad0[0x1fe];
    u16 h1fe;
    u8 pad200[0x21c - 0x200];
    u32 w21c;
} Self;

extern void PartyMenu_ShowSharedMessagePanelIfNeeded(void);
extern void PartyMenu_EnsureAndClearWindowStorage(void *, s32);
extern void PartyMenu_BuildUnitTypeRows(void *);

s32 PartyMenu_InitializeUnitTypeListWindow(Self *self) {
    PartyMenu_ShowSharedMessagePanelIfNeeded();
    self->w21c &= ~0x200;
    self->h1fe = 0x10;
    PartyMenu_EnsureAndClearWindowStorage(self, self->h1fe << 4);
    PartyMenu_BuildUnitTypeRows(self);
    return 0;
}
