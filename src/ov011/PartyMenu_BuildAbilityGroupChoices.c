#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off

typedef struct {
    s16 h0;
    s16 h2;
    u32 w[32];
} Tab;

typedef struct {
    u8 pad0[0x208];
    s32 w208;
    u8 pad20c[0x218 - 0x20c];
    Tab *tab;
} Self;

typedef struct {
    u8 pad0[4];
    u8 b4 : 1;
} Ent;

typedef struct {
    u32 w0;
    u32 w4;
} L8;

extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern void PartyMenu_ShowAbilityGroupMessagePanel(Self *);
extern u32 Unit_GetProperty(u8 *, s32);
extern s32 PartyMenu_GetEntryMode(void);
extern s32 Unit_HasFixedLoadoutAbilityGroup(u8 *);
extern Ent *AbilityGroup_GetData(s32);
extern void AbilityGroup_CopyUnitMask(void *, L8 *);
extern s32 BitArray_Test(L8 *, u32);
extern s32 Unit_SummarizeAbilityGroupLearning(u8 *, u32, u32 *);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern s32 PartyMenu_CompareAbilityGroupChoices(s32 *, s32 *);
extern u8 PartyMenu_GetAbilityGroupSelector(Self *);
extern s32 UiTextPanel_SetNormalBrightnessById(s32, s32);

s32 PartyMenu_BuildAbilityGroupChoices(Self *self0) {
    Tab *tab;
    Ent *p;
    u8 *o;
    s32 k;
    u32 a5;
    u32 a10;
    s32 r;
    u32 x;
    s32 w;
    s32 z;
    struct { L8 l8; u32 l10; } st;
    u8 buf[100];
    o = PartyMenu_GetSelectedEntry(self0);
    tab = self0->tab;
    z = 0;
    tab->h0 = z;
    w = self0->w208;
    if (w != 0x63 && w != 0x64 && w != 0x65) goto go;
    tab->h2 = 0;
    return 0;
go:
    PartyMenu_ShowAbilityGroupMessagePanel(self0);
    a5 = (u8)Unit_GetProperty(o, 5);
    a10 = (u8)Unit_GetProperty(o, 0xa);
    if (PartyMenu_GetEntryMode() == 3) {
        x = (u8)Unit_GetProperty(o, 0xa);
        if (x != 0) {
            tab->w[tab->h2] = x;
            tab->h2 = tab->h2 + 1;
        }
        x = (u8)Unit_GetProperty(o, 0xb);
        if (x != 0) {
            tab->w[tab->h2] = x;
            tab->h2 = tab->h2 + 1;
        }
        if (Unit_HasFixedLoadoutAbilityGroup(o) != 0) {
            tab->w[tab->h2] = 0x56;
            tab->h2 = tab->h2 + 1;
        }
    } else {
        k = 1;
        goto c1;
    b1:
        if (tab->h2 >= 0x20) {
            goto done;
        }
        p = AbilityGroup_GetData(k);
        AbilityGroup_CopyUnitMask((u8 *)p + 4, &st.l8);
        if (BitArray_Test(&st.l8, a5) != 0 || p->b4) {
            r = Unit_SummarizeAbilityGroupLearning(o, (u8)k, &st.l10);
            if (k == a10 || p->b4 || r != 0) {
                tab->w[tab->h2] = k & 0xff;
                tab->h2 = tab->h2 + 1;
            }
        }
        k++;
    c1:
        if (k < 0x60) goto b1;
    }
done:
    Array_SortRecordsWithWorkspace(buf, tab->w, 4, tab->h2, PartyMenu_CompareAbilityGroupChoices);
    a10 = PartyMenu_GetAbilityGroupSelector(self0);
    k = z;
    goto c2;
b2:
    if (a10 == tab->w[k]) {
        tab->h0 = k;
        goto fin;
    }
    k++;
c2:
    if (k < tab->h2) goto b2;
fin:
    x = tab->h2 <= 1 ? 0 : (x = 0, 1);
    return UiTextPanel_SetNormalBrightnessById(0x25, x);
}
