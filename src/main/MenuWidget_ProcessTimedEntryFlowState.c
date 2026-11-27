#include "types.h"
typedef struct { u16 a; u16 cnt; } Pe;
typedef struct { u16 a, b, c, d; } Ent;
typedef struct { u8 b0; u8 b1; u16 h2; u16 h4; u8 pad[6]; } R;
typedef struct {
    u8 b0, b1, b2, b3;
    u16 h4;
    u8 p6[7];
    u8 b0d;
    u8 p0e[0x410 - 0xe];
    R r[1];
    u8 p41c[0x454 - 0x41c];
    void *f454;
    u32 pad458;
    u32 f45c;
} Q;
typedef struct { u8 a; u8 b; u16 h; } T4;
typedef struct { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; s32 b5 : 1; } Fl;
typedef struct {
    u8 p0[0x7c];
    u8 b7c, b7d, b7e, b7f;
    u8 p80;
    u8 b81, b82, p83;
    Fl f84;
    u8 f88[0xac - 0x88];
    s32 fac;
    u8 b0;
    u8 pb1;
    struct { u16 h2; u8 b4; u8 p5; } e[8];
    u8 pend[0xc8 - 0xd0 + 0x20];
} Sx;
typedef struct { u32 b0 : 1; u32 rest : 31; } Fb;
typedef struct { u32 f0, f4, f8, fc; u16 h10, h12; u32 f14, f18, f1c; Fb f20; u16 h24, p26; u32 f28; u16 h2c, p2e; u32 f30; } W;
extern struct { u32 p; Q *q; } gMenuWidgetTimedEntryFlowState;
extern u32 MenuWidget_ReadTimedMessageHostResult(u32, void *);
extern u32 SaveData_GetFlag(s32);
extern void SaveData_SetFlag(s32, s32);
extern u32 MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(s32);
extern u32 MenuWidget_DestroyIfClosed(u32);
extern void MenuWidget_SetNestedListHitTestEnabled(u32, s32);
extern void MenuWidget_SetInteractionEnabled(u32, s32);
extern u32 MenuWidget_IsTimedMessageHostOpen(u32);
extern u32 MenuWidget_TryReadPackedChoiceHostResult(u32, void *);
extern u32 MenuWidget_FindPackedChoiceType(void *, u32);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern u32 MenuWidget_DestroyTimedMessageHostIfClosed(u32);
extern u32 MenuWidget_IsReady(u32);
extern u32 MenuWidget_TryReadContentSelectionResult(u32, void *);
extern void MenuWidget_CopyListSelectionSnapshot(u32, void *);
extern u32 MenuWidget_IsCompositeContentRefreshIdle(u32);
extern void MenuWidget_SetCompositeInputEnabled(u32, s32);
extern void MenuWidget_TryCopyCompositePageSelection(u32, void *);
extern u32 MenuWidget_CanChangeCompositeEntry(u32);
extern s32 MenuWidget_StepHostListSelection(void *);
extern void MenuWidget_ReconfigureCompositeMenu(u32, u32, u32, void *);
extern void Sound_PlayMenuEffect(s32);
extern void UiWindow_AdjustDefaultAnimatedNumber(s32);
extern void Inventory_AdjustQuantity(u32, s32);
extern u32 MenuWidget_AdvanceTimedMessageAndApplyActions(void *);
extern u32 UiWindow_IsDefaultNumberAnimationComplete(void);
extern u32 UiWindow_IsRequestComplete(u32);
extern void UiWindow_DestroyRequest(u32);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 UiWindow_CreateMessageRequest(void *);
extern void UiWindow_OpenRequest(void);
extern s32 UiWindow_GetDefaultNumericWindowState(void);
extern u32 Graphics_IsLastRequestedScreenFadeComplete(void);

typedef struct { u16 h0, h2, h4, h6; T4 t8, tc, t10; W w; } L;

s32 MenuWidget_ProcessTimedEntryFlowState(Sx *self)
{
    L l;
    switch (self->b7c) {
    case 0:
    case 1:
        break;
    case 2: {
        if (MenuWidget_ReadTimedMessageHostResult(*(u32 *)((u8 *)self + 0xc8), &l.h6) == 0) break;
        if (SaveData_GetFlag(0x7a4) == 0 && MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) != 0) {
            gMenuWidgetTimedEntryFlowState.q->b0 = 3;
            SaveData_SetFlag(0x7a4, 1);
            self->b82 = 1;
            return 0x13;
        }
        return 3;
    }
    case 19:
        return 0x14;
    case 20:
        *(u32 *)((u8 *)self + 0xd8) = MenuWidget_DestroyIfClosed(*(u32 *)((u8 *)self + 0xd8));
        if (*(u32 *)((u8 *)self + 0xd8) != 0) break;
        switch (self->b82) {
        case 1:
            return 3;
        case 2:
            MenuWidget_SetNestedListHitTestEnabled(*(u32 *)((u8 *)self + 0xd0), 1);
            MenuWidget_SetInteractionEnabled(*(u32 *)((u8 *)self + 0xd0), 1);
            return 9;
        }
        break;
    case 3:
        return 6;
    case 4:
        if (MenuWidget_IsTimedMessageHostOpen(*(u32 *)((u8 *)self + 0xc8)) == 0) break;
        return 5;
    case 5:
        return 6;
    case 6: {
        if (MenuWidget_TryReadPackedChoiceHostResult(*(u32 *)((u8 *)self + 0xcc), &l.t10) == 0) break;
        gMenuWidgetTimedEntryFlowState.q->b0 = l.t10.b;
        gMenuWidgetTimedEntryFlowState.q->b1 = MenuWidget_FindPackedChoiceType((u8 *)self + 0x88, gMenuWidgetTimedEntryFlowState.q->b0);
        switch (l.t10.a) {
        case 1:
            gMenuWidgetTimedEntryFlowState.q->h4 = l.t10.h;
            if (gMenuWidgetTimedEntryFlowState.q->h4 != 0xffff) {
                switch (gMenuWidgetTimedEntryFlowState.q->b1) {
                case 0:
                    gMenuWidgetTimedEntryFlowState.q->b2 = 0;
                    break;
                case 1:
                case 2:
                case 3:
                    gMenuWidgetTimedEntryFlowState.q->b2 = 4;
                    break;
                case 4:
                    gMenuWidgetTimedEntryFlowState.q->b2 = 7;
                    break;
                }
            }
            UiWindow_RequestDefaultNumericWindowClose();
            return 7;
        case 2:
            gMenuWidgetTimedEntryFlowState.q->b0 = 6;
            return 0x15;
        }
        break;
    }
    case 7:
        *(u32 *)((u8 *)self + 0xcc) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)self + 0xcc));
        *(u32 *)((u8 *)self + 0xc8) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)self + 0xc8));
        if (*(u32 *)((u8 *)self + 0xcc) == 0 && *(u32 *)((u8 *)self + 0xc8) == 0) {
            return gMenuWidgetTimedEntryFlowState.q->h4 != 0xffff ? 0xb : 8;
        }
        break;
    case 8:
        return 9;
    case 9: {
        if (gMenuWidgetTimedEntryFlowState.q->b0 == 3 && SaveData_GetFlag(0x4b) == 0 && MenuWidget_IsReady(*(u32 *)((u8 *)self + 0xd0)) != 0) {
            MenuWidget_SetInteractionEnabled(*(u32 *)((u8 *)self + 0xd0), 0);
            SaveData_SetFlag(0x4b, 1);
            self->b82 = 2;
            return 0x13;
        }
        if (MenuWidget_TryReadContentSelectionResult(*(u32 *)((u8 *)self + 0xd0), &l.tc) == 0) break;
        gMenuWidgetTimedEntryFlowState.q->b3 = l.tc.a;
        gMenuWidgetTimedEntryFlowState.q->b2 = l.tc.b;
        gMenuWidgetTimedEntryFlowState.q->h4 = l.tc.h;
        MenuWidget_CopyListSelectionSnapshot(*(u32 *)((u8 *)self + 0xd0), (u8 *)gMenuWidgetTimedEntryFlowState.q + 0x436);
        if (gMenuWidgetTimedEntryFlowState.q->b3 == 1) {
            gMenuWidgetTimedEntryFlowState.q->f454 = (u8 *)gMenuWidgetTimedEntryFlowState.q + 0x436;
        } else {
            gMenuWidgetTimedEntryFlowState.q->f454 = 0;
            if (gMenuWidgetTimedEntryFlowState.q->b0 == 3) UiWindow_RequestDefaultNumericWindowClose();
        }
        return 0xa;
    }
    case 10:
        *(u32 *)((u8 *)self + 0xd0) = MenuWidget_DestroyIfClosed(*(u32 *)((u8 *)self + 0xd0));
        if (*(u32 *)((u8 *)self + 0xd0) != 0) break;
        switch (gMenuWidgetTimedEntryFlowState.q->b3) {
        case 1:
            return 0xb;
        case 2:
            return 4;
        }
        break;
    case 11:
        return 0xc;
    case 12:
        if (self->f84.b4 != 0) {
            if (MenuWidget_IsCompositeContentRefreshIdle(*(u32 *)((u8 *)self + 0xd4)) == 0) break;
            MenuWidget_SetCompositeInputEnabled(*(u32 *)((u8 *)self + 0xd4), 1);
            self->f84.b4 = 0;
            break;
        } else {
            u32 r4;
            if (MenuWidget_TryReadContentSelectionResult(*(u32 *)((u8 *)self + 0xd4), &l.t8) != 0) {
                gMenuWidgetTimedEntryFlowState.q->b3 = l.t8.a;
                r4 = 0;
                gMenuWidgetTimedEntryFlowState.q->b2 = l.t8.b;
                gMenuWidgetTimedEntryFlowState.q->h4 = l.t8.h;
                MenuWidget_TryCopyCompositePageSelection(*(u32 *)((u8 *)self + 0xd4), (u8 *)gMenuWidgetTimedEntryFlowState.q + 0x458);
                if (gMenuWidgetTimedEntryFlowState.q->b3 == 5) {
                    gMenuWidgetTimedEntryFlowState.q->f45c = (u32)gMenuWidgetTimedEntryFlowState.q + 0x458;
                    r4 = 1;
                } else {
                    gMenuWidgetTimedEntryFlowState.q->f45c = r4;
                    if (gMenuWidgetTimedEntryFlowState.q->b3 != 4 && gMenuWidgetTimedEntryFlowState.q->b0 == 3) {
                        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) == 0) r4 = 1;
                    }
                }
                if (r4 != 0) UiWindow_RequestDefaultNumericWindowClose();
                return 0xd;
            } else {
                s32 v;
                if (MenuWidget_CanChangeCompositeEntry(*(u32 *)((u8 *)self + 0xd4)) == 0) break;
                v = MenuWidget_StepHostListSelection(self);
                if (v == -1) break;
                MenuWidget_TryCopyCompositePageSelection(*(u32 *)((u8 *)self + 0xd4), &l.h4);
                MenuWidget_SetCompositeInputEnabled(*(u32 *)((u8 *)self + 0xd4), 0);
                v = (u16)v;
                MenuWidget_ReconfigureCompositeMenu(*(u32 *)((u8 *)self + 0xd4), gMenuWidgetTimedEntryFlowState.q->b2, v, &l.h4);
                self->f84.b4 = 1;
                {
                    Pe *p = (Pe *)gMenuWidgetTimedEntryFlowState.q->f454;
                    if (p != 0) {
                        R *e = &gMenuWidgetTimedEntryFlowState.q->r[gMenuWidgetTimedEntryFlowState.q->b0d];
                        Ent *d = (Ent *)((u8 *)p + 6 + p->cnt * 8);
                        d->b = e->h4;
                        d->c = v;
                        d->d = e->b1;
                    }
                }
                Sound_PlayMenuEffect(8);
                break;
            }
        }
    case 13:
        *(u32 *)((u8 *)self + 0xd4) = MenuWidget_DestroyIfClosed(*(u32 *)((u8 *)self + 0xd4));
        if (*(u32 *)((u8 *)self + 0xd4) != 0) break;
        switch (gMenuWidgetTimedEntryFlowState.q->b3) {
        case 1:
        case 3:
        case 4:
            return 0xe;
        case 5:
            self->b81 = 1;
            return 0x18;
        case 2:
            if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.q->b0) != 0) return 8;
            gMenuWidgetTimedEntryFlowState.q->f454 = 0;
            return 4;
        }
        break;
    case 14:
        self->b7f = 0xc;
        self->f84.b0 = 0;
        self->f84.b1 = 0;
        return 0xf;
    case 15: {
        u32 v2;
        if (MenuWidget_ReadTimedMessageHostResult(*(u32 *)((u8 *)self + 0xc8), &l.h2) == 0) break;
        v2 = ((T4 *)&l.h2)->b;
        switch (v2) {
        case 4:
            if (self->f84.b0 == 0) {
                UiWindow_AdjustDefaultAnimatedNumber(-self->fac);
                self->f84.b0 = 1;
            }
            break;
        case 5:
            if (self->f84.b1 == 0) {
                s32 i;
                i = 0;
                goto c5;
            b5:
                Inventory_AdjustQuantity(self->e[i].h2, (s8)-self->e[i].b4);
                i++;
            c5:
                if (i < self->b0) goto b5;
                self->f84.b1 = 1;
            }
            break;
        case 10:
            if (self->f84.b1 == 0) {
                s32 i;
                i = 0;
                goto c10;
            b10:
                Inventory_AdjustQuantity(self->e[i].h2, (s8)self->e[i].b4);
                i++;
            c10:
                if (i < self->b0) goto b10;
                self->f84.b1 = 1;
            }
            break;
        }
        v2 = ((T4 *)&l.h2)->b;
        self->b7f = v2;
        if (v2 == 4) {
            self->b7d = 0x1e;
            return 0x10;
        }
        if (MenuWidget_AdvanceTimedMessageAndApplyActions(self) == 0) break;
        return 0x12;
    }
    case 16:
        if (self->b7f == 4) {
            if (UiWindow_IsDefaultNumberAnimationComplete() == 0) break;
        }
        if (self->b7f == 5) {
            if (UiWindow_IsRequestComplete(*(u32 *)((u8 *)self + 0xdc)) == 0) break;
            UiWindow_DestroyRequest(*(u32 *)((u8 *)self + 0xdc));
            *(u32 *)((u8 *)self + 0xdc) = 0;
        }
        if (self->b7d != 0) {
            self->b7d--;
            break;
        }
        if (MenuWidget_AdvanceTimedMessageAndApplyActions(self) != 0) return 0x12;
        return 0xf;
    case 17:
        if (self->b7f == 5) {
            if (UiWindow_IsRequestComplete(*(u32 *)((u8 *)self + 0xdc)) == 0) break;
            UiWindow_DestroyRequest(*(u32 *)((u8 *)self + 0xdc));
            *(u32 *)((u8 *)self + 0xdc) = 0;
        }
        if (gMenuWidgetTimedEntryFlowState.q->b0 == 3) {
            if (self->b7e != 1) return 4;
        }
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.q->b0) == 0) {
            if (self->f84.b2 != 0) return 0x17;
            gMenuWidgetTimedEntryFlowState.q->f454 = 0;
            return 4;
        }
        return 8;
    case 18:
        *(u32 *)((u8 *)self + 0xc8) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)self + 0xc8));
        if (*(u32 *)((u8 *)self + 0xc8) != 0) break;
        if (self->b7f == 5) {
            MI_CpuFill8(&l.w, 0, 0x34);
            l.w.f28 = (u32)self;
            l.w.h24 = 0xafee;
            if (self->b0 >= 2) l.w.h24 = 0xafef;
            l.w.h2c = 3;
            MI_CpuFill8(&l.w, 0, 0x24);
            {
            u32 fl;
            l.w.f0 = 1;
            fl = *(u32 *)&l.w.f20; fl |= 8; fl &= ~1; fl |= 1;
            l.w.fc = 0;
            l.w.f18 = 0;
            l.w.f1c = 1;
            l.w.h10 = 0x7fff;
            l.w.h12 = 0x7fff;
            l.w.f4 = 0;
            l.w.f8 = 1;
            l.w.f0 = 1;
            *(u32 *)&l.w.f20 = fl;
            }
            *(u32 *)((u8 *)self + 0xdc) = UiWindow_CreateMessageRequest(&l.w);
            UiWindow_OpenRequest();
            return 0x11;
        }
        if (gMenuWidgetTimedEntryFlowState.q->b0 == 3) {
            if (self->b7e != 1) return 4;
        }
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.q->b0) == 0) {
            if (self->f84.b2 != 0) return 0x17;
            gMenuWidgetTimedEntryFlowState.q->f454 = 0;
            return 4;
        }
        return 8;
    case 21: {
        *(u32 *)((u8 *)self + 0xcc) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)self + 0xcc));
        if (*(u32 *)((u8 *)self + 0xcc) != 0) break;
        if (UiWindow_GetDefaultNumericWindowState() != 6) break;
        if (MenuWidget_ReadTimedMessageHostResult(*(u32 *)((u8 *)self + 0xc8), &l.h0) == 0) break;
        return 0x16;
    }
    case 22:
        *(u32 *)((u8 *)self + 0xc8) = MenuWidget_DestroyTimedMessageHostIfClosed(*(u32 *)((u8 *)self + 0xc8));
        if (*(u32 *)((u8 *)self + 0xc8) != 0) break;
        return 0x19;
    case 23:
    case 24:
        if (self->f84.b5 != 0) {
            if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
            self->f84.b5 = 0;
        }
        if (UiWindow_GetDefaultNumericWindowState() == 6) return 0x19;
        break;
    }
    return 0;
}
