#include "types.h"
#include "ui_list.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
} Ent;

typedef struct {
    u8 pad0[0x7c];
    UiList *rec;
    u8 pad80[0x1fe - 0x80];
    s16 cnt;
    u8 pad200[0x218 - 0x200];
    Ent *tab;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_TestFlagSafe(u8 *, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern void PartyMenu_SizeListWindowToRows(void *, s32, s32, s32);

s32 PartyMenu_BuildUnitFlagRows(Self *self) {
    u8 *o;
    s32 i;
    s32 n;
    o = PartyMenu_GetSelectedEntry(self);
    n = 0;
    MI_CpuFill8(self->tab, 0, self->cnt * 8);
    i = 0;
    goto cond;
body:
    if (Unit_TestFlagSafe(o, i) != 0) {
        self->tab[n].h4 = i;
        self->tab[n].w0 = Msg_GetString(self->tab[n].h4 + 0x2ee0, 0, 0);
        n++;
    }
    i++;
cond:
    if (i < self->cnt) goto body;
    UiList_ConfigureGrid(self->rec, self->rec->columnCount, (u16)n, 0);
    UiList_SetScrollAndSelection(self->rec, 0, 0, 0);
    PartyMenu_SizeListWindowToRows(self, n, 5, 1);
    return n;
}
