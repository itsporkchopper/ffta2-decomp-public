#include "ui_object.h"

typedef struct {
    u8 pad0[0x1fe];
    u16 h1fe;
} Self;

extern void PartyMenu_ShowSharedMessagePanelIfNeeded(void);
extern void PartyMenu_EnsureAndClearWindowStorage(void *, s32);
extern void PartyMenu_BuildUnitFlagRows(void *);
extern u32 *UiElement_FindById(void *, s32);

s32 PartyMenu_InitializeUnitFlagListWindow(Self *self) {
    u32 *element;
    PartyMenu_ShowSharedMessagePanelIfNeeded();
    self->h1fe = 0x49;
    PartyMenu_EnsureAndClearWindowStorage(self, self->h1fe << 3);
    element = UiElement_FindById(&((UiObj *)self)->elementStorage, 0xd);
    element[2] |= 0x40000000;
    PartyMenu_BuildUnitFlagRows(self);
    return 0;
}
