#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 lo : 8;
    u32 state : 7;
    u32 x15 : 1;
    u32 nib : 4;
    u32 x20 : 8;
    u32 fA : 1;
    u32 fB : 1;
    u32 fC : 1;
    u32 fD : 1;
} W;

typedef struct {
    u32 type : 6;
    u32 rest : 26;
} Ty;

typedef struct {
    u32 a400;
    u32 a404;
    u32 a408;
    u32 a40c;
    Ty a410;
} R;

typedef struct {
    u16 a;
    u16 b;
    u32 c;
} T;

typedef struct {
    u8 p0[0x7c];
    u32 f7c;
    u32 f80;
    u32 f84;
    u8 p1[0x598 - 0x88];
    R r;
    u32 f5ac;
    u32 f5b0;
    u32 f5b4;
    u32 f5b8;
    u8 f5bc;
    u8 p2[3];
    u32 f5c0;
    T t[8];
    u8 p3[0x7e0 - 0x5c4 - 64];
    W w;
} S;

typedef struct {
    u16 a;
    u16 b;
    u32 c;
} D;

extern D gBattleMenuRetainedChoiceState;
extern u32 gBattleMenuCurrentTextRequestEnabled;
extern s32 Obj_GetSelectedItemById(u32 h);
extern void Obj_ClearCurrentById(u32 h);
extern void UiTextPanel_HideById(s32 a);
extern void UiWindow_SetCurrentTextRequestEnabled(u32 a);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void MsgGroup_Unload(s32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u8 *AbilityData_GetRecord(u32 a);
extern s32 BattleMenu_MapAbilityKindToChoiceType(s32 a);

void BattleMenu_ProcessChoiceConfirmation(S *s)
{
    s32 a = Obj_GetSelectedItemById(s->f84);
    R *r = &s->r;
    switch (s->w.state) {
    case 0:
        if (a == 3) {
            s->w.fA = 0;
            s->w.fC = 1;
            *(u32 *)&r->a410 = 0;
            r->a410.type = 1;
            r->a400 = s->f80;
            r->a404 = s->f5ac;
            r->a408 = 0;
            UiTextPanel_HideById(0x20);
        } else {
            s->w.fA = 1;
            s->f5b8 = 0;
            switch (a) {
            case 4:
                s->f5b4 = 0x10000004;
                break;
            case 2:
                s->f5b4 = 0x10000003;
                break;
            case 1:
                s->f5b4 = s->w.fB ? 0x10000006 : 0x10000005;
                s->f5b8 = s->w.nib;
                break;
            }
            MsgGroup_Unload(0x2f);
            MsgGroup_Unload(0x1e);
            MsgGroup_Unload(0x1f);
            UiTextPanel_HideById(0x10);
            UiTextPanel_HideById(0x20);
            HelpWindow_RequestClose();
        }
        break;
    case 1:
        if (a == 5) {
            s->w.fA = 1;
            s->f5b4 = 0x31f;
            s->f5b8 = 0;
            UiTextPanel_HideById(0x10);
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
        } else {
            s->w.fA = 0;
            s->w.fC = 1;
            *(u32 *)&r->a410 = 0;
            r->a410.type = 2;
            r->a400 = s->f80;
            r->a404 = s->f5ac;
            r->a408 = 0;
            switch (a) {
            case 6: r->a408 = Unit_GetProperty(s->f7c, 10); break;
            case 7: r->a408 = Unit_GetProperty(s->f7c, 11); break;
            case 8: r->a408 = 0x56; break;
            case 9: r->a408 = 0x58; break;
            }
        }
        break;
    case 2:
    case 5:
    case 6:
    case 10: {
        T *t = &s->t[a - 10];
        u8 *p = AbilityData_GetRecord(t->a);
        s32 k = BattleMenu_MapAbilityKindToChoiceType(p[0xf]);
        if (k >= 0) {
            s->w.fA = 0;
            s->w.fC = 1;
            *(u32 *)&r->a410 = 0;
            r->a410.type = k;
            r->a400 = s->f80;
            r->a404 = s->f5ac;
            r->a408 = 0;
        } else {
            s->w.fA = 1;
            s->f5b4 = t->a;
            s->f5b8 = t->b;
            s->f5bc = p[0xf];
            if (s->w.state != 5 && s->w.state != 6) {
            } else {
                s->f5bc = 9;
            }
            UiTextPanel_HideById(0x10);
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
        }
        if (s->w.state != 6) {
            gBattleMenuRetainedChoiceState.a = t->a;
            gBattleMenuRetainedChoiceState.b = t->b;
        }
        if (s->w.state == 2) {
            gBattleMenuRetainedChoiceState.c = t->a;
        }
        break;
    }
    case 3:
        s->w.fA = 0;
        s->w.fC = 1;
        *(u32 *)&r->a410 = 0;
        r->a410.type = 4;
        r->a400 = s->f80;
        r->a404 = s->f5ac;
        r->a408 = a - 10;
        break;
    case 4:
        s->w.fA = 1;
        s->f5b4 = gBattleMenuRetainedChoiceState.a;
        s->f5b8 = gBattleMenuRetainedChoiceState.b;
        *(u16 *)&s->f5c0 = *(u16 *)((u8 *)s + 0x5c4 + (a - 10) * 2);
        s->f5bc = 6;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    case 8:
        s->w.fA = 1;
        s->f5b4 = gBattleMenuRetainedChoiceState.a;
        s->f5b8 = gBattleMenuRetainedChoiceState.b;
        *(u8 *)&s->f5c0 = a - 10;
        s->f5bc = 3;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    case 9:
        s->w.fA = 1;
        s->f5b4 = gBattleMenuRetainedChoiceState.a;
        s->f5b8 = gBattleMenuRetainedChoiceState.b;
        s->f5c0 = *(u32 *)((u8 *)s + 0x5c4 + (a - 10) * 4);
        s->f5bc = 7;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        UiWindow_RequestDefaultNumericWindowClose();
        HelpWindow_RequestClose();
        break;
    case 7: {
        T *e = &s->t[a - 10];
        s->w.fA = 1;
        s->f5b4 = e->a;
        s->f5b8 = gBattleMenuRetainedChoiceState.b;
        s->f5bc = 2;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    case 11: {
        u32 v = *(u32 *)((u8 *)s + 0x5c4 + (a - 10) * 4);
        s->w.fA = 1;
        s->f5b4 = gBattleMenuRetainedChoiceState.a;
        s->f5b8 = gBattleMenuRetainedChoiceState.b;
        s->f5c0 = v;
        s->f5bc = 1;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    case 12: {
        T *e = &s->t[a - 10];
        s->w.fA = 1;
        s->f5b4 = e->a;
        s->f5b8 = e->b;
        s->f5c0 = s->f5b0;
        s->f5bc = 10;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    }
    Obj_ClearCurrentById(s->f84);
}
