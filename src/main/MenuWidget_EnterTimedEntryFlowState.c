#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; u16 h4; u8 pad6[0x456]; u32 f45c; } T;
typedef struct { u16 a; u16 pada; u32 fl0 : 1; u32 fl1 : 1; u32 pad : 30; } S8;
typedef struct { u32 fl0 : 1; u32 pad : 31; } S4;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d;
    u8 b7e;
    u8 pad7f;
    u8 b80;
    u8 pad81;
    u8 b82;
    u8 pad83;
    u32 pad84_0 : 3;
    s32 f84_3 : 1;
    u32 pad84_4 : 1;
    u32 f84_5 : 1;
    u32 pad84_6 : 26;
    u8 b88[0x20];
    u8 ba8;
    u8 pada9[3];
    u32 fac;
    u8 bb0;
    u8 padb1[9];
    u8 bba;
    u8 padbb[0xd];
    void *fc8;
    void *fcc;
    void *fd0;
    void *fd4;
    void *fd8;
} O;
extern struct { u32 pad; T *p; } gMenuWidgetTimedEntryFlowState[];
extern u8 gMenuWidgetTimedEntryRequirementMessagePresetStorage[][3];
extern char abs_0000b00a[];
extern char abs_0000b05f[];
extern char abs_0000aff1[];
extern void MI_CpuFill8(void *, u32, u32);
extern void *MenuWidget_CreateTimedMessageHost(s32, void *);
extern void MenuWidget_InitializeHostChoiceSelection(O *);
extern void MenuWidget_SetNestedListHitTestEnabled(void *, s32);
extern void *MenuWidget_CreateMessageRequestHost(u32);
extern void *MenuWidget_CreatePackedChoiceHost(u32, void *, void *);
extern s32 MenuWidget_GetPackedChoiceCodeByType(void *, u32);
extern void MenuWidget_RequestMessageHostClose(void *);
extern void MenuWidget_Dismiss(void *);
extern void *MenuWidget_CreateListSelectionHost(u32, void *, u32);
extern void MenuWidget_CloseTree(void *);
extern s32 MenuWidget_CanStepHostListSelection(O *);
extern void *MenuWidget_CreateCompositeMenu(u32, u32, void *, u32);
extern s32 MenuWidget_BuildEntryGroupDisplayData(u32, void *, s32);
extern void Text_SetEntryDetailSubstitutions(void *);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void MenuWidget_SetTimedMessageHostMessageId(void *, u32);
extern void MenuWidget_SetTimedMessageHostPreset(void *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern void MenuWidget_EnsureDefaultNumericWindow(O *);

s32 MenuWidget_EnterTimedEntryFlowState(O *o, u32 st)
{
    S8 sa;
    S8 sb;
    S4 sc;
    T *p;
    s32 t;
    if (o == 0) return 0;
    if (o->state == st) return 1;
    switch (st) {
    case 2:
        MI_CpuFill8(&sa, 0, 8);
        sa.fl1 = 1;
        o->fc8 = MenuWidget_CreateTimedMessageHost(0, &sa);
        MenuWidget_InitializeHostChoiceSelection(o);
        break;
    case 19: {
        u32 x;
        switch (o->b82) {
        case 1:
            x = (u32)abs_0000b00a;
            break;
        case 2:
            MenuWidget_SetNestedListHitTestEnabled(o->fd0, 0);
            x = (u32)abs_0000b05f;
            break;
        }
        o->fd8 = MenuWidget_CreateMessageRequestHost(x);
        break;
    }
    case 3:
        o->fcc = MenuWidget_CreatePackedChoiceHost(gMenuWidgetTimedEntryFlowState[0].p->b0, o->b88 - 0, o->fc8);
        break;
    case 4: {
        s32 r;
        MenuWidget_InitializeHostChoiceSelection(o);
        r = MenuWidget_GetPackedChoiceCodeByType(o->b88, gMenuWidgetTimedEntryFlowState[0].p->b0);
        MI_CpuFill8(&sb, 0, 8);
        sb.fl0 = 1;
        sb.fl1 = 1;
        sb.a = r;
        o->fc8 = MenuWidget_CreateTimedMessageHost(2, &sb);
        break;
    }
    case 5:
        o->fcc = MenuWidget_CreatePackedChoiceHost(gMenuWidgetTimedEntryFlowState[0].p->b0, o->b88, o->fc8);
        break;
    case 7:
        MenuWidget_RequestMessageHostClose(o->fcc);
        MenuWidget_RequestMessageHostClose(o->fc8);
        break;
    case 8:
        if (o->fd0 != 0) MenuWidget_Dismiss(o->fd0);
        o->fd0 = MenuWidget_CreateListSelectionHost(gMenuWidgetTimedEntryFlowState[0].p->b1, (u8 *)gMenuWidgetTimedEntryFlowState[0].p + 0xc, *(u32 *)((u8 *)gMenuWidgetTimedEntryFlowState[0].p + 0x454));
        break;
    case 10:
        MenuWidget_CloseTree(o->fd0);
        break;
    case 11:
        if (o->fd4 != 0) MenuWidget_Dismiss(o->fd4);
        MI_CpuFill8(&sc, 0, 4);
        o->f84_3 = MenuWidget_CanStepHostListSelection(o);
        p = gMenuWidgetTimedEntryFlowState[0].p;
        sc.fl0 = o->f84_3;
        o->fd4 = MenuWidget_CreateCompositeMenu(p->b2, p->h4, &sc, p->f45c);
        break;
    case 13:
        MenuWidget_CloseTree(o->fd4);
        break;
    case 14: {
        s32 r4;
        u32 r5;
        r4 = 1;
        o->b80 = MenuWidget_BuildEntryGroupDisplayData(gMenuWidgetTimedEntryFlowState[0].p->h4, o->b88 + 0x20 - 0 , 0);
        if (gMenuWidgetTimedEntryFlowState[0].p->b3 == 4) r4 = 0;
        if (r4 != 0 && o->b80 != 0) MenuWidget_BuildEntryGroupDisplayData(gMenuWidgetTimedEntryFlowState[0].p->h4, (u8 *)o + 0xa8, 1);
        Text_SetEntryDetailSubstitutions((u8 *)o + 0xa8);
        if (r4 != 0) {
            switch (o->b80) {
            case 0:
                if (o->fac == 0) {
                    r5 = 3;
                } else {
                    r5 = gMenuWidgetTimedEntryRequirementMessagePresetStorage[o->ba8][o->bb0];
                }
                break;
            case 1:
                if (o->ba8 == 1) r5 = 0x11; else r5 = 0xa;
                break;
            case 2:
                r5 = 0xb;
                break;
            case 3:
                r5 = 0xc;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                r5 = (u8)(o->bba + 0xc);
                break;
            }
            if (o->b80 == 0) o->b7e = 0; else o->b7e = 1;
        } else {
            o->b7e = 2;
            r5 = 0x12;
        }
        o->fc8 = MenuWidget_CreateTimedMessageHost(r5, 0);
        break;
    }
    case 18:
        MenuWidget_RequestMessageHostClose(o->fc8);
        break;
    case 21:
        MenuWidget_RequestMessageHostClose(o->fcc);
        UiWindow_RequestDefaultNumericWindowClose();
        MenuWidget_SetTimedMessageHostMessageId(o->fc8, (u32)abs_0000aff1);
        MenuWidget_SetTimedMessageHostPreset(o->fc8, 1);
        break;
    case 22:
        MenuWidget_RequestMessageHostClose(o->fc8);
        Sound_PlayMenuEffect(5);
        break;
    case 24:
        Graphics_RequestScreenFade(1, 3, 0x10, 0);
        o->f84_5 = 0;
        break;
    case 26:
        break;
    }
    o->state = st;
    t = st & 0xff;
    switch (t) {
    case 3:
    case 4:
    case 5:
    case 14:
        MenuWidget_EnsureDefaultNumericWindow(o);
        break;
    }
    return 1;
}
