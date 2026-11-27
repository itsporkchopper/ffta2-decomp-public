#include "types.h"

typedef struct {
    u32 lo : 8;
    u32 state : 7;
    u32 x15 : 1;
    u32 nib : 4;
    u32 n20 : 4;
    u32 n24 : 4;
    u32 fA : 1;
    u32 fB : 1;
    u32 fC : 1;
    u32 fD : 1;
} W;

typedef struct {
    u32 st : 8;
    u32 rest : 24;
} W2;

typedef struct {
    u32 type : 6;
    u32 rest : 26;
} Ty;

typedef struct {
    u32 a400;
    u32 a404;
    u32 a408;
    u16 hw0;
    u16 hw1;
    Ty a410;
} R;

typedef struct {
    u32 a, b, c, d;
} V4;

typedef struct {
    u8 p0[0x78];
    u32 f78;
    u32 f7c;
    u32 f80;
    s32 f84;
    u8 p1[0x598 - 0x88];
    R r;
    u32 f5ac;
    u32 f5b0;
    V4 v5b4;
    u8 p3[0x7c4 - 0x5c4];
    V4 v7c4;
    u8 f7d4;
    u8 f7d5;
    u8 f7d6;
    u8 p4;
    u16 f7d8;
    u16 f7da;
    u16 f7dc;
    u16 f7de;
    W w;
    W2 w2;
} S;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u16 fc;
    u16 fe;
    u32 idx : 6;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 m1 : 8;
    u32 m2 : 8;
    u32 n1 : 4;
    u32 n2 : 4;
} Q;

typedef struct {
    u32 a, b, c, d;
    u32 lo : 8;
    u32 m1 : 8;
    u32 m2 : 8;
    u32 hi : 8;
} G;

typedef struct {
    u16 a;
    u16 pad;
} E;

typedef struct {
    u8 b;
    u8 pad[3];
} E2;

extern u32 gBattleMenuChoiceHost;
extern E gBattleMenuFirstRememberedChoiceValue[];
extern E2 gBattleMenuFirstRememberedChoiceDisplayRow[];
extern V4 gBattleMenuChoiceResult;
extern G gBattleMenuChoiceConfiguration;
extern void BattleMenu_ResetChoiceState(void);
extern void BattleMenu_CreateCurrentChoiceList(S *s, u32 a);
extern void UiObj_SendReadyMessage(S *s, s32 a, s32 b);
extern void UiObj_SetRect(S *s, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ShowTree(S *s);
extern s32 Stub_ReturnZero(S *s, s32 a);
extern void UiObj_SendControlEvent(S *s, u32 a, s32 b);
extern void UiObj_RequestDestroy(S *s);
extern void BattleMenu_CreateChoiceHost(R *r);
extern u32 BattleSlot_GetProperty(u32 a, u32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Obj_RequestOpenById(s32 h);
extern s32 MsgGroup_GetLoadState(u32 a);
extern s32 Obj_IsCurrentById(s32 h);
extern void Obj_ClearCurrentById(s32 h);
extern void Obj_SetCurrentById(s32 h);
extern s32 Obj_GetSelectedItemById(s32 h);
extern s32 Obj_GetChoiceIndexById(s32 h);
extern u32 Obj_GetChoiceDisplayRowById(s32 h, s32 a);
extern void Obj_RequestCloseById(s32 h);
extern s32 Obj_GetStateById(s32 h);
extern void Obj_DestroyById(s32 *h);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern s32 UiTextPanel_GetStateById(s32 a);
extern s32 UiTextPanel_GetTouchStateById(s32 a);
extern void UiTextPanel_SetNormalBrightnessById(s32 a, s32 b);
extern u32 Pad_GetPressed(void);
extern void Sound_PlayMenuEffect(s32 a);
extern void BattleMenu_UpdateSelectedChoiceText(S *s);
extern u32 BattleMenu_GetSelectedChoiceHelpMessageId(S *s);
extern u32 BattleMenu_ToggleOrUpdateHelpWindow(S *s, s32 a);
extern s32 BattleMenu_ProcessRootChoiceExit(S *s);
extern s32 BattleMenu_ProcessChoiceCancelRequest(S *s);
extern void BattleMenu_ProcessChoiceConfirmation(S *s);
extern void EventScript_SetBattleMenuHelpResumeFlag(s32 a);
extern s32 EventScript_GetBattleMenuHelpResumeFlag(void);

#pragma opt_propagation off
s32 BattleMenu_HandleChoiceHostMessage(S *s, u32 *msg)
{
    s32 kind = msg[0];
    switch (kind) {
    case 1: {
        Q *q = (Q *)msg[1];
        u32 t;
        gBattleMenuChoiceHost = (u32)s;
        t = q->f0;
        s->f80 = t;
        s->f7c = BattleSlot_GetProperty(t, 0x4a);
        s->w.state = q->idx;
        s->f5ac = q->f4;
        s->f5b0 = q->f8;
        s->w.fA = 0;
        s->w.x15 = 0;
        s->w.fC = 0;
        s->w.n20 = q->n1;
        s->w.n24 = q->n2;
        s->f84 = -1;
        s->w2.st = 0;
        s->f7d8 = 0xffff;
        s->f7d4 = 0xff;
        s->f7d5 = 0xff;
        s->f7da = q->fc;
        s->f7dc = q->fe;
        MI_CpuFill8(&s->v5b4, 0, 0x10);
        MI_CpuFill8(&s->r, 0, 0x14);
        MI_CpuFill8(&s->v7c4, 0, 0x10);
        s->r.hw0 = s->f7da;
        s->r.hw1 = s->f7dc;
        if (q->b6) {
            BattleMenu_ResetChoiceState();
        }
        if (q->m1 != 0 && q->idx != 11 && q->idx != 12) {
            gBattleMenuFirstRememberedChoiceValue[q->idx].a = q->m1;
            gBattleMenuFirstRememberedChoiceDisplayRow[q->idx].b = q->m2;
        }
        gBattleMenuChoiceResult = s->v5b4;
        BattleMenu_CreateCurrentChoiceList(s, q->b7);
        if (s->f7d4 == 0xff) {
            UiObj_SendReadyMessage(s, 0, 0);
        }
        UiObj_SetRect(s, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(s);
        break;
    }
    case 7:
        Obj_RequestOpenById(s->f84);
        s->f7d4 = 0xff;
        s->f7d5 = 0xff;
        s->f7d6 = 0xff;
        break;
    case 13:
        switch (msg[1]) {
        case 0x8000:
            BattleMenu_UpdateSelectedChoiceText(s);
            if (UiTextPanel_GetStateById(0x10) == 4) {
                s32 f;
                f = BattleMenu_GetSelectedChoiceHelpMessageId(s) == 0xffff ? 0 : (f = 0, 1);
                UiTextPanel_SetNormalBrightnessById(0x10, f);
            }
        case 0x8003:
            break;
        default:
            goto end;
        }
        s->w2.st = BattleMenu_ToggleOrUpdateHelpWindow(s, msg[1] == 0x8000);
        if (s->w2.st != 0) {
            if (Obj_IsCurrentById(s->f84) != 0) {
                Obj_ClearCurrentById(s->f84);
            }
        }
        goto end;
    case 8:
        if (s->f7d4 != 0xff && MsgGroup_GetLoadState(s->f7d4) != 2) goto end;
        if (s->f7d5 != 0xff && MsgGroup_GetLoadState(s->f7d5) != 2) goto end;
        if (s->f7d6 != 0xff && MsgGroup_GetLoadState(s->f7d6) != 2) goto end;
        if (s->f7d4 != 0xff || s->f7d5 != 0xff || s->f7d6 != 0xff) {
            UiObj_SendReadyMessage(s, 0, 0);
        }
        if (s->w2.st != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                s->w2.st = 0;
            }
            if (s->w2.st == 0) {
                if (Obj_IsCurrentById(s->f84) == 0) {
                    Obj_SetCurrentById(s->f84);
                }
            }
            goto end;
        }
        if (s->w.x15 != 0) {
            if ((Pad_GetPressed() & 0x800) || UiTextPanel_GetTouchStateById(0x10) == 3) {
                u32 st;
                Sound_PlayMenuEffect(8);
                BattleMenu_UpdateSelectedChoiceText(s);
                UiObj_SendControlEvent(s, 0x8003, Obj_GetSelectedItemById(s->f84));
                st = s->w2.st;
                if (st == 6) {
                    EventScript_SetBattleMenuHelpResumeFlag(0);
                } else if (st == 3) {
                    EventScript_SetBattleMenuHelpResumeFlag(1);
                }
                goto end;
            }
        }
        if (s->w.x15 != 0) {
            if ((Pad_GetPressed() & 0x400) || UiTextPanel_GetTouchStateById(0x20) == 3) {
                if ((s->f5ac & 1) != 0) {
                    if (BattleMenu_ProcessRootChoiceExit(s) != 0) goto fe34;
                    goto next;
                } else {
                    Sound_PlayMenuEffect(10);
                }
            }
        }
    next:
        switch (Obj_GetStateById(s->f84)) {
        case 7:
            if (s->f7de == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                Sound_PlayMenuEffect(1);
                BattleMenu_ProcessChoiceConfirmation(s);
                gBattleMenuFirstRememberedChoiceValue[s->w.state].a = Obj_GetSelectedItemById(s->f84);
                gBattleMenuFirstRememberedChoiceDisplayRow[s->w.state].b = Obj_GetChoiceDisplayRowById(s->f84, Obj_GetChoiceIndexById(s->f84));
                Obj_RequestCloseById(s->f84);
                s->w.x15 = 0;
            }
            break;
        case 8:
            Sound_PlayMenuEffect(10);
            break;
        case 9:
            if (BattleMenu_ProcessChoiceCancelRequest(s) != 0) {
            fe34:
                Sound_PlayMenuEffect(4);
                gBattleMenuFirstRememberedChoiceValue[s->w.state].a = 0;
                gBattleMenuFirstRememberedChoiceDisplayRow[s->w.state].b = 0;
                Obj_RequestCloseById(s->f84);
                s->w.x15 = 0;
            }
            break;
        case 10:
        case 11:
            if (s->f7de != 0) {
                UiObj_SendControlEvent(s, 0x8000, Obj_GetSelectedItemById(s->f84));
            }
            break;
        case 2:
            if (EventScript_GetBattleMenuHelpResumeFlag() != 0) {
                if (HelpWindow_IsClosed() != 0) {
                    u32 st;
                    BattleMenu_UpdateSelectedChoiceText(s);
                    UiObj_SendControlEvent(s, 0x8003, Obj_GetSelectedItemById(s->f84));
                    st = s->w2.st;
                    if (st == 6) {
                        EventScript_SetBattleMenuHelpResumeFlag(0);
                    } else if (st == 3) {
                        EventScript_SetBattleMenuHelpResumeFlag(1);
                    }
                } else {
                    UiObj_SendControlEvent(s, 0x8000, Obj_GetSelectedItemById(s->f84));
                }
            } else {
                UiObj_SendControlEvent(s, 0x8000, Obj_GetSelectedItemById(s->f84));
            }
            s->w.x15 = 1;
            break;
        case 5:
            Obj_DestroyById(&s->f84);
            break;
        case 6:
            if (s->w.fA != 0) {
                gBattleMenuChoiceResult = s->v5b4;
            }
            gBattleMenuChoiceConfiguration.m1 = gBattleMenuFirstRememberedChoiceValue[s->w.state].a;
            gBattleMenuChoiceConfiguration.m2 = gBattleMenuFirstRememberedChoiceDisplayRow[s->w.state].b;
            UiObj_RequestDestroy(s);
            if (s != 0) {
                s->f78 |= 0x80;
            }
            break;
        }
        goto end;
    case 2:
        gBattleMenuChoiceHost = 0;
        if (s->w.fC != 0) {
            BattleMenu_CreateChoiceHost(&s->r);
        }
        goto end;
    default:
        return Stub_ReturnZero(s, 0);
    }
end:
    return 0;
}
