#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 cnt;
    u8 pad[3];
    u32 w[256];
    u32 padw;
    u16 h[256];
} PartyMenuChoiceRowsAccess;

typedef struct {
    u32 u0;
    u32 u4;
    u32 u8;
    u32 uc;
    u32 u10;
    u16 u14;
    s16 u16_;
    u8 u18;
    u8 u19;
    u8 u1a;
    u8 initialSelectionIndex;
    u32 u1c;
    u32 u20;
    u32 u24;
    u8 pad28[0x10];
    u8 u38;
    u8 pad39[0xf];
    u32 u48;
} PartyMenuSelectionInputAccess;

extern void MI_CpuFill8(void *, s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern s32 UiTextPanel_GetMinimumGroupY(void);
extern s32 PartyMenu_GetEntryMode(void);
extern void *Obj_CreateListWindow(void *, void *);
extern void PartyMenu_UpdateTextPanel(void *);

void PartyMenu_CreateViewChoiceWindow(u8 *self) {
    PartyMenuSelectionInputAccess selectionInput;
    PartyMenuChoiceRowsAccess *choiceRows = (PartyMenuChoiceRowsAccess *)(self + 0xd4);
    s32 n = 0;
    s32 id;
    MI_CpuFill8(&selectionInput, 0, 0x4c);
    selectionInput.u20 = 0;
    selectionInput.u24 = 0;
    MI_CpuFill8(choiceRows, 0, 0x510);
    selectionInput.u4 = 1;
    selectionInput.u8 = 1;
    selectionInput.uc = 3;
    selectionInput.initialSelectionIndex = 0;
    selectionInput.u20 = 3;
    selectionInput.u38 = 0x48;
    selectionInput.u48 |= 0xc;
    switch (PartyMenu_GetEntryMode()) {
    case 0:
    case 4:
        choiceRows->w[0] = Msg_GetString(0x237e, 0, 0);
        choiceRows->h[0] = 3;
        choiceRows->w[1] = Msg_GetString(0x237f, 0, 0);
        choiceRows->h[1] = 5;
        choiceRows->w[2] = Msg_GetString(0x2380, 0, 0);
        choiceRows->h[2] = 6;
        choiceRows->w[3] = Msg_GetString(0x2381, 0, 0);
        choiceRows->h[3] = 7;
        n = 4;
        if (PartyMenu_GetEntryMode() == 0) {
            choiceRows->w[4] = Msg_GetString(0x2382, 0, 0);
            choiceRows->h[4] = 8;
            n = 5;
        }
        PartyMenu_UpdateTextPanel(self);
        break;
    case 1:
        choiceRows->w[0] = Msg_GetString(0x23b5, 0, 0);
        choiceRows->h[0] = 10;
        choiceRows->w[1] = Msg_GetString(0x237c, 0, 0);
        choiceRows->h[1] = 2;
        choiceRows->w[2] = Msg_GetString(0x237d, 0, 0);
        choiceRows->h[2] = 4;
        choiceRows->w[3] = Msg_GetString(0x23b6, 0, 0);
        choiceRows->h[3] = 11;
        n = 4;
        break;
    case 2:
        choiceRows->w[0] = Msg_GetString(0x2382, 0, 0);
        choiceRows->h[0] = 12;
        choiceRows->w[1] = Msg_GetString(0x237c, 0, 0);
        choiceRows->h[1] = 2;
        choiceRows->w[2] = Msg_GetString(0x237d, 0, 0);
        choiceRows->h[2] = 4;
        choiceRows->w[3] = Msg_GetString(0x23b6, 0, 0);
        choiceRows->h[3] = 11;
        n = 4;
        break;
    case 3:
        choiceRows->w[0] = Msg_GetString(0x237c, 0, 0);
        choiceRows->h[0] = 2;
        choiceRows->w[1] = Msg_GetString(0x237d, 0, 0);
        choiceRows->h[1] = 4;
        choiceRows->w[2] = Msg_GetString(0x2383, 0, 0);
        choiceRows->h[2] = 9;
        n = 3;
        break;
    }
    selectionInput.u14 = 0;
    selectionInput.u16_ = UiTextPanel_GetMinimumGroupY() - 0xc4;
    id = 0;
    goto c2;
l2:
    if (*(u16 *)(self + 0x5ee) == choiceRows->h[id]) {
        selectionInput.initialSelectionIndex = id;
        goto done;
    }
    id++;
c2:
    if (id < n) goto l2;
done:
    choiceRows->cnt = n;
    selectionInput.u1a = choiceRows->cnt;
    Obj_CreateListWindow(&selectionInput, choiceRows);
}
