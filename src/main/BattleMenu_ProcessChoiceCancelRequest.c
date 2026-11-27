#include "types.h"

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

extern u32 gBattleMenuCurrentTextRequestEnabled;
extern struct { u16 a; u16 b; u16 c; } gBattleMenuFirstRememberedChoiceValue;
extern u32 Obj_GetLastChoiceKeyMaskById(u32 h);
extern void Obj_ClearCurrentById(u32 h);
extern void MsgGroup_Unload(s32 a);
extern void Sound_PlayMenuEffect(s32 a);
extern void UiWindow_AdvanceCurrentTextRequest(void);
extern void UiTextPanel_HideById(s32 a);
extern void UiWindow_SetCurrentTextRequestEnabled(u32 a);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern u32 Unit_GetProperty(u32 a, u32 b);

s32 BattleMenu_ProcessChoiceCancelRequest(S *s)
{
    u32 f = 0;
    R *r = &s->r;
    if (Obj_GetLastChoiceKeyMaskById(s->f84) & 0x100) {
        f = 1;
        goto L1c8;
    }
    switch (s->w.state) {
    case 0:
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
    case 6:
    case 11:
    case 12:
    L1c8:
        if ((s->f5ac & 4) == 0) {
            Sound_PlayMenuEffect(10);
            return 0;
        }
        if (f != 0) {
            MsgGroup_Unload(0x2f);
            MsgGroup_Unload(0x1e);
            MsgGroup_Unload(0x1f);
            gBattleMenuCurrentTextRequestEnabled = 0;
        }
        Obj_ClearCurrentById(s->f84);
        s->w.fA = 1;
        s->f5b8 = 0;
        s->f5b4 = (Obj_GetLastChoiceKeyMaskById(s->f84) & 0x100) ? 0x10000002 : 0x10000001;
        UiWindow_RequestDefaultNumericWindowClose();
        UiTextPanel_HideById(0x10);
        UiTextPanel_HideById(0x20);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        return 1;
    case 1:
    case 2:
    case 4:
        *(u32 *)&r->a410 = f;
        r->a410.type = s->w.state - 1;
        r->a408 = f;
        if (s->w.state == 1) {
            UiWindow_AdvanceCurrentTextRequest();
        }
        break;
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        *(u32 *)&r->a410 = f;
        r->a410.type = 2;
        r->a408 = f;
        switch (gBattleMenuFirstRememberedChoiceValue.c) {
        case 6: r->a408 = Unit_GetProperty(s->f7c, 10); break;
        case 7: r->a408 = Unit_GetProperty(s->f7c, 11); break;
        case 8: r->a408 = 0x56; break;
        case 9: r->a408 = 0x58; break;
        }
        UiWindow_RequestDefaultNumericWindowClose();
        break;
    }
    s->w.fA = 0;
    s->w.fC = 1;
    r->a400 = s->f80;
    r->a404 = s->f5ac;
    Obj_ClearCurrentById(s->f84);
    return 1;
}
