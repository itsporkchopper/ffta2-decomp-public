#include "types.h"

typedef struct {
    u16 a0;
    u16 a1;
    u16 a2;
    u16 a3;
} Q;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    Q q[1];
} P;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u8 *f8;
} E;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u16 f6;
    u8 pad8[5];
    u8 fd;
    u8 pad_e[0x402];
    E e[1];
    u8 pad_f[0x454 - 0x410 - 12];
    P *f454;
    u8 pad458[4];
    s32 f45c;
    u8 pad460[8];
    s32 f468;
} G;

typedef struct {
    u32 f0;
    u32 f4;
    G *f8;
} H;

typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 f7d;
    u8 pad7e[2];
    s32 b0 : 1;
    s32 b1 : 1;
    u8 pad84[0x10];
    s32 f94;
    s32 f98;
    s32 f9c;
    s32 fa0;
} S;

typedef struct {
    u8 a;
    u8 b;
    u16 c;
} T;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} T7;

extern H gMenuWidgetGridContentFlowObject;
extern u8 data_0211b7f0[];

extern s32 MenuWidget_TryReadValueChoiceHostResult(s32, void *);
extern void MenuWidget_SetVariantSelector(s32);
extern s32 UiWindow_DestroyChoiceHostIfClosed(s32);
extern s32 MenuWidget_TryReadContentSelectionResult(s32, void *);
extern void MenuWidget_CopyListSelectionSnapshot(s32, void *);
extern s32 ItemSelect_TryConsumeResult(s32, void *);
extern s32 MenuWidget_TryGetIndexedMessageHostResult(s32, void *);
extern s32 MenuWidget_DestroyIfClosed(s32);
extern s32 ItemSelect_PollAndDestroyClosedWindow(s32);
extern s32 MenuWidget_DestroyObjectWhenClosed(s32);
extern s32 MenuWidget_IsCompositeContentRefreshIdle(s32);
extern void MenuWidget_SetCompositeInputEnabled(s32, s32);
extern void MenuWidget_TryCopyCompositePageSelection(s32, void *);
extern void MenuWidget_RequestGridObjectTreeClose(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern s32 MenuWidget_CanChangeCompositeEntry(s32);
extern s32 MenuWidget_StepCompositeListSelection(S *);
extern void MenuWidget_ReconfigureCompositeMenu(s32, s32, u32, void *);
extern void Sound_PlayMenuEffect(s32);
extern s32 MenuWidget_ProcessCompositeGridSelection(S *);
extern s32 MenuWidget_IsGridObjectReady(s32);
extern void MenuWidget_SetEntryGridMaskedIconsVisible(s32, s32);
extern s32 MenuWidget_TryReadEntryGridResult(s32, void *);
extern void MenuWidget_CopyGridSelectionAndScroll(s32, void *);
extern s32 MenuWidget_CanProcessEntryGridInput(s32);
extern u32 MenuWidget_ReadGridEntryCycleInput(S *);
extern void MenuWidget_TrySelectGridEntryById(s32, u32);
extern s32 MenuWidget_DestroyGridObjectWhenClosed(s32);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);

s32 MenuWidget_ProcessGridContentFlowState(S *s)
{
    T7 t7;
    T7 q18;
    u32 q14;
    T t10;
    T t14;
    u32 x8;
    u32 x4;
    u8 pr[2];
    u16 buf;
    s32 r4;
    switch (s->f7c) {
    case 2:
    case 3:
        return 4;
    case 4:
        if (MenuWidget_TryReadValueChoiceHostResult(s->f94, pr) == 0) break;
        gMenuWidgetGridContentFlowObject.f8->f0 = pr[1];
        gMenuWidgetGridContentFlowObject.f8->f1 = data_0211b7f0[gMenuWidgetGridContentFlowObject.f8->f0];
        switch (pr[0]) {
        case 1:
            if (gMenuWidgetGridContentFlowObject.f8->f0 == 2) {
                s->f7d = 2;
                s->b0 = 1;
                return 0x15;
            } else if (gMenuWidgetGridContentFlowObject.f8->f0 == 1) {
                MenuWidget_SetVariantSelector(1);
            } else {
                MenuWidget_SetVariantSelector(0);
            }
            return 5;
        case 2:
            gMenuWidgetGridContentFlowObject.f8->f0 = 8;
            return 0x15;
        }
        break;
    case 5:
        s->f94 = UiWindow_DestroyChoiceHostIfClosed(s->f94);
        if (s->f94 != 0) break;
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            return 6;
        case 1:
            return 6;
        case 2:
            return 6;
        case 3:
            return 0xc;
        case 4:
            return 3;
        }
        break;
    case 6:
        return 7;
    case 7:
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            if (MenuWidget_TryReadContentSelectionResult(s->f98, &t7) == 0) break;
            gMenuWidgetGridContentFlowObject.f8->f4 = t7.a;
            gMenuWidgetGridContentFlowObject.f8->f3 = t7.b;
            gMenuWidgetGridContentFlowObject.f8->f6 = t7.c;
            MenuWidget_CopyListSelectionSnapshot(s->f98, (u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x436);
            if (t7.a == 1) {
                gMenuWidgetGridContentFlowObject.f8->f454 = (P *)((u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x436);
            } else {
                gMenuWidgetGridContentFlowObject.f8->f454 = 0;
            }
            return 8;
        case 1:
            if (ItemSelect_TryConsumeResult(s->f98, &q18) == 0) break;
            if (q18.a != 1) {
                if (q18.a != 2) break;
            }
            return 8;
        case 2:
            if (MenuWidget_TryGetIndexedMessageHostResult(s->f98, &q14) == 0) break;
            return 8;
        case 3:
        case 4:
            break;
        }
        break;
    case 8:
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            s->f98 = MenuWidget_DestroyIfClosed(s->f98);
            if (s->f98 != 0) break;
            switch (gMenuWidgetGridContentFlowObject.f8->f4) {
            case 1:
                return 9;
            default:
                return 3;
            }
        case 1:
            s->f98 = ItemSelect_PollAndDestroyClosedWindow(s->f98);
            if (s->f98 != 0) break;
            return 3;
        case 2:
            s->f98 = MenuWidget_DestroyObjectWhenClosed(s->f98);
            if (s->f98 != 0) break;
            return 3;
        case 3:
        case 4:
            return 3;
        }
        break;
    case 9:
    case 18:
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            return 0xa;
        case 1:
        case 2:
            break;
        case 3:
            return 0x13;
        case 4:
            break;
        }
        break;
    case 10:
    case 19:
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            if (s->b1 != 0) {
                if (MenuWidget_IsCompositeContentRefreshIdle(s->f9c) == 0) return 0;
                MenuWidget_SetCompositeInputEnabled(s->f9c, 1);
                s->b1 = 0;
                break;
            }
            if (MenuWidget_TryReadContentSelectionResult(s->f9c, &t10) != 0) {
                gMenuWidgetGridContentFlowObject.f8->f4 = t10.a;
                gMenuWidgetGridContentFlowObject.f8->f3 = t10.b;
                gMenuWidgetGridContentFlowObject.f8->f6 = t10.c;
                MenuWidget_TryCopyCompositePageSelection(s->f9c, (u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x458);
                if (t10.a == 5) {
                    gMenuWidgetGridContentFlowObject.f8->f45c = (s32)((u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x458);
                    s->f7d = 1;
                    Graphics_RequestScreenFade(1, 3, 0x10, 0);
                } else {
                    gMenuWidgetGridContentFlowObject.f8->f45c = 0;
                }
                return 0xb;
            }
            if (MenuWidget_CanChangeCompositeEntry(s->f9c) == 0) break;
            r4 = MenuWidget_StepCompositeListSelection(s);
            if (r4 == -1) break;
            MenuWidget_TryCopyCompositePageSelection(s->f9c, &buf);
            MenuWidget_SetCompositeInputEnabled(s->f9c, 0);
            r4 = (u16)r4;
            MenuWidget_ReconfigureCompositeMenu(s->f9c, gMenuWidgetGridContentFlowObject.f8->f3, r4, &buf);
            s->b1 = 1;
            {
                P *p = gMenuWidgetGridContentFlowObject.f8->f454;
                if (p != 0) {
                    E *e = &gMenuWidgetGridContentFlowObject.f8->e[gMenuWidgetGridContentFlowObject.f8->fd];
                    Q *q = &p->q[p->f2];
                    q->a1 = e->f4;
                    q->a2 = r4;
                    q->a3 = e->f1;
                }
            }
            Sound_PlayMenuEffect(8);
            break;
        case 3:
            r4 = MenuWidget_ProcessCompositeGridSelection(s);
            if (r4 != 0) return r4;
            break;
        case 1:
        case 2:
        case 4:
            break;
        }
        break;
    case 11:
    case 20:
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            s->f9c = MenuWidget_DestroyIfClosed(s->f9c);
            if (s->f9c != 0) break;
            if (s->f7d != 1) return 6;
            return 0x16;
        case 3:
            s->f9c = MenuWidget_DestroyIfClosed(s->f9c);
            if (s->f9c != 0) break;
            if (s->f7d != 1) return 0x11;
            return 0x16;
        case 1:
        case 2:
        case 4:
            break;
        }
        break;
    case 12:
        return 0xe;
    case 13:
        if (MenuWidget_IsGridObjectReady(s->fa0) == 0) break;
        MenuWidget_SetEntryGridMaskedIconsVisible(s->fa0, 0);
        return 0x12;
    case 14:
        if (MenuWidget_TryReadEntryGridResult(s->fa0, &t14) != 0) {
            gMenuWidgetGridContentFlowObject.f8->f4 = t14.a;
            gMenuWidgetGridContentFlowObject.f8->f3 = t14.b;
            gMenuWidgetGridContentFlowObject.f8->f6 = t14.c;
            MenuWidget_CopyGridSelectionAndScroll(s->fa0, (u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x460);
            if (t14.a == 1) {
                gMenuWidgetGridContentFlowObject.f8->f468 = (s32)((u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x460);
                return 0x10;
            }
            gMenuWidgetGridContentFlowObject.f8->f468 = 0;
            return 0xf;
        }
        if (MenuWidget_CanProcessEntryGridInput(s->fa0) == 0) break;
        r4 = MenuWidget_ReadGridEntryCycleInput(s);
        if (r4 == 0xffff) break;
        MenuWidget_TrySelectGridEntryById(s->fa0, r4);
        Sound_PlayMenuEffect(8);
        break;
    case 16:
        MenuWidget_TryReadEntryGridResult(s->fa0, &x8);
        if (*(u8 *)&x8 == 3) break;
        return 0x12;
    case 17:
        MenuWidget_TryReadEntryGridResult(s->fa0, &x4);
        if (*(u8 *)&x4 == 5) break;
        return 0xe;
    case 15:
        s->fa0 = MenuWidget_DestroyGridObjectWhenClosed(s->fa0);
        if (s->fa0 != 0) break;
        return 3;
    case 21:
        if (s->b0 != 0) {
            if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
            s->b0 = 0;
        }
        s->f94 = UiWindow_DestroyChoiceHostIfClosed(s->f94);
        if (s->f94 != 0) break;
        return 0x17;
    case 22:
        if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
        s->f9c = MenuWidget_DestroyIfClosed(s->f9c);
        s->fa0 = MenuWidget_DestroyGridObjectWhenClosed(s->fa0);
        if (s->f9c == 0 && s->fa0 == 0) return 0x17;
        break;
    }
    return 0;
}
