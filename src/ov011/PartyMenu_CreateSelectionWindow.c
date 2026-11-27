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
extern void *Obj_CreateListWindow(void *, void *);
extern void Obj_RequestOpenById(void);
extern void Obj_SetCurrentById(void *);

s32 PartyMenu_CreateSelectionWindow(u8 *self) {
    PartyMenuSelectionInputAccess selectionInput;
    PartyMenuChoiceRowsAccess *choiceRows = (PartyMenuChoiceRowsAccess *)(self + 0x88);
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
    selectionInput.u20 = 4;
    selectionInput.u48 |= 4;
    selectionInput.u38 = 0x48;
    id = 0x23a7;
    goto c1;
l1:
    choiceRows->w[n] = Msg_GetString(id, 0, 0);
    choiceRows->h[n] = id - 0x23a6;
    n++;
    id++;
c1:
    if (id <= 0x23b4) goto l1;
    selectionInput.u14 = 0;
    selectionInput.u16_ = UiTextPanel_GetMinimumGroupY() - 0xc4;
    choiceRows->cnt = n;
    selectionInput.u1a = (n > 8) ? 8 : n;
    selectionInput.initialSelectionIndex = id = 0;
    goto c2;
l2:
    if (*(u16 *)(self + 0x59a) == choiceRows->h[id]) {
        selectionInput.initialSelectionIndex = id;
        goto done;
    }
    id++;
c2:
    if (id < n) goto l2;
done:
    *(void **)(self + 0x80) = Obj_CreateListWindow(&selectionInput, choiceRows);
    Obj_RequestOpenById();
    Obj_SetCurrentById(*(void **)(self + 0x80));
    return 1;
}
