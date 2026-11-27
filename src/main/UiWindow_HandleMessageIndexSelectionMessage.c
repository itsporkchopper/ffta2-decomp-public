#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct { u32 f : 1; } B1;
typedef struct { s32 f : 1; } B2;
typedef struct { u8 a, b; } Pr;
typedef struct { u8 n; Pr x[3]; Pr y[3]; } S;
typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fc; s16 h10; s16 h12; u8 b14; u8 b15; u8 pad16[2];
    s32 f18; s32 f1c; u32 f20;
} P0;
typedef struct {
    u8 pad0[4]; s32 f4; s32 f8; u8 padc[4]; s32 f10; s16 h14; s16 h16; s16 h18; u8 b1a; u8 b1b;
    u8 pad1c[4]; u32 f20; s32 f24; u8 pad28[0x20]; u32 f48;
} P1;
typedef struct {
    u8 pad0[0x7c];
    u8 st;
    u8 st2;
    u8 b7e;
    u8 b7f;
    u8 b80[0x44];
    s32 fc4;
    u32 fc8;
    s32 fcc;
    s32 fd0;
    s32 fd4;
} O;
typedef struct { s32 f0; s32 f4; s32 f8; } Msg;

extern struct { u8 pad[0x38]; O *f38; } gUiWindows;
extern const char gUiWindowMessageIndexSelectionLoadDescriptors[];
extern const u8 gUiWindowMessageIndexSelectionRestrictedIndicesStorage[];
extern const u16 gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage[];
extern char abs_000007cd[];
extern char abs_00000171[];
extern void MI_CpuCopy8(s32, void *, s32);
extern s32 MenuWidget_PassesMessageIndexSelectionGroupGate(void);
extern s32 SaveData_GetFlag(s32);
extern s32 ResourceLoad_Start(const char *, s32, O *);
extern void UiObj_SetRect(O *, s32, s32, s32, s32);
extern s32 MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(void *, s32);
extern s32 UiWindow_CreateChildRequestSequenceHost(O *, S *);
extern void UiObj_ShowTree(O *);
extern void ResourceLoad_RequestDestroy(s32);
extern void UiObj_RequestDestroy(O *);
extern void UiWindow_UpdateMessageIndexSelectionSequence(O *);
extern void MI_CpuFill8(void *, s32, s32);
extern u8 UiWindow_CalculateConsecutiveMessageWidth(u32, s32);
extern s32 MenuWidget_HasMessageIndexSelectionRestriction(s32);
extern s32 EventScript_GetSceneResourceEntryId(void);
extern void SaveData_SetByteVariable(s32, s32);
extern void SaveData_SetSelectedMessageIndex(s32);
extern void MenuWidget_SetEntryResultBonusSelector(s32);
extern void Sound_PlayMenuExtEffect(s32);
extern s32 MenuGraphics_PollLowerSubDisplayTextTransition(void);
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u16);
extern void UiWindow_AdvanceChildSequenceWaitCommand(void);
extern void UiWindow_OpenMessageIndexSelectionPrompt(O *, s32, s32);
extern s32 Stub_ReturnZero(O *, s32);

s32 UiWindow_HandleMessageIndexSelectionMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1:
        MI_CpuCopy8(m->f4, (u8 *)o + 0xd8, 8);
        o->st = 0;
        o->st2 = 0;
        o->fc8 = 0;
        o->fd0 = 0;
        if (MenuWidget_PassesMessageIndexSelectionGroupGate() == 0) {
            ((B1 *)&o->fc8)->f = 1;
        }
        if (SaveData_GetFlag((s32)abs_000007cd) != 0) {
            ((B1 *)&o->fc8)->f = 1;
        }
        o->fd4 = ResourceLoad_Start(gUiWindowMessageIndexSelectionLoadDescriptors, 4, o);
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        gUiWindows.f38 = o;
        break;
    case 7:
        if (o->st2 == 0) {
            S s;
            o->b7f = MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(&o->b80[0], 0x41);
            s.n = 0;
            s.x[s.n].a = 0;
            s.x[s.n].b = 0;
            s.y[s.n].a = 0;
            s.y[s.n].b = 0;
            s.n++;
            s.x[s.n].a = 1;
            s.x[s.n].b = 0xf;
            s.y[s.n].a = 1;
            s.y[s.n].b = 0;
            s.n++;
            s.x[s.n].a = 2;
            s.x[s.n].b = 0xf;
            s.y[s.n].a = 2;
            s.y[s.n].b = 0;
            s.n++;
            o->fcc = UiWindow_CreateChildRequestSequenceHost(o, &s);
            o->st = 1;
            o->st2 = 1;
            UiObj_ShowTree(o);
        } else {
            if (o->fd4 != 0) {
                ResourceLoad_RequestDestroy(o->fd4);
                o->fd4 = 0;
            }
            o->st = 6;
            UiObj_RequestDestroy(o);
            o->st2 = 3;
        }
        break;
    case 8:
        if (o->st2 == 1) {
            UiWindow_UpdateMessageIndexSelectionSequence(o);
        }
        break;
    case 0x12:
        switch (m->f4) {
        case 0: {
            P0 *p = (P0 *)m->f8;
            MI_CpuFill8(p, 0, 0x24);
            p->f0 = 1;
            p->f4 = 0;
            p->f8 = 0;
            p->fc = 0;
            p->f18 = 0;
            p->f1c = 1;
            p->f20 |= 8;
            p->h10 = 0x7fff;
            p->h12 = 0x7fff;
            p->f4 = 0;
            p->f8 = 1;
            p->f0 = 2;
            p->b14 = 0xc8;
            p->b15 = 0x18;
            p->h12 = 3;
            p->f20 |= 6;
            return 0x909a;
        }
        case 1: {
            P1 *p = (P1 *)m->f8;
            s32 v;
            s32 three;
            s32 z;
            s32 two;
            MI_CpuFill8(p, 0, 0x4c);
            z = 0;
            p->f20 = z;
            three = 3;
            p->f24 = z;
            two = 2;
            p->f4 = three;
            p->f8 = three;
            v = 0x90;
            p->f10 = two;
            p->h18 = v;
            p->h14 = (0x100 - v) / 2;
            p->h16 = three + 0x18;
            p->h16 = p->h16 + 1;
            p->b1a = 6;
            p->b1b = z;
            p->f48 |= 0xc;
            return o->b7f;
        }
        case 2: {
            P0 *p = (P0 *)m->f8;
            MI_CpuFill8(p, 0, 0x24);
            p->f0 = 1;
            p->f4 = 0;
            p->f8 = 0;
            p->fc = 0;
            p->f18 = 0;
            p->f1c = 1;
            p->f20 |= 8;
            p->h10 = 0x7fff;
            p->h12 = 0x7fff;
            p->f8 = 1;
            p->f4 = 2;
            p->f0 = 0;
            p->b14 = UiWindow_CalculateConsecutiveMessageWidth(0xa7f8, 0x41);
            if (p->b14 < 0xfc) p->b14 = 0xfc;
            p->b15 = 0x38;
            p->h12 = -4;
            p->f20 |= 2;
            return o->b80[0] + 0xa7f8;
        }
        }
        break;
    case 0xe: {
        s32 *out = (s32 *)m->f8;
        u32 i;
        *(u16 *)out = o->b80[m->f4] + 0x3a98;
        if (((B2 *)&o->fc8)->f != 0) {
            if (MenuWidget_HasMessageIndexSelectionRestriction(o->b80[m->f4]) != 0) {
                out[1] = 1;
            }
        }
        i = 0;
        goto c1;
    b1:
        if (gUiWindowMessageIndexSelectionRestrictedIndicesStorage[i] == o->b80[m->f4]) goto e1;
        i++;
    c1:
        if (i < 3) goto b1;
    e1:
        if (i >= 3) break;
        i = 0;
        goto c2;
    b2:
        if (gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage[i] == EventScript_GetSceneResourceEntryId()) out[1] = 1;
        i++;
    c2:
        if (i < 1) goto b2;
        break;
    }
    case 0xf:
        return o->b80[m->f4] + 0xa7f8;
    case 0x10:
        if (o->fd0 != 0) {
            if (o->b7e == 0) break;
            if (m->f4 == 0) {
                SaveData_SetByteVariable((s32)abs_00000171, o->b7e);
                SaveData_SetSelectedMessageIndex(o->b7e);
                MenuWidget_SetEntryResultBonusSelector(o->b7e);
                Sound_PlayMenuExtEffect(0x13);
                if (MenuGraphics_PollLowerSubDisplayTextTransition() == 0) {
                    MenuGraphics_StartLowerSubDisplayTextTransition(o->b7e + 0x3a98);
                }
                UiWindow_AdvanceChildSequenceWaitCommand();
            } else {
                o->b7e = 0;
            }
        } else {
            s32 fl = 1;
            if (m->f8 & 1) {
                fl = 0;
                o->b7e = fl;
            } else {
                o->b7e = o->b80[m->f4];
            }
            UiWindow_OpenMessageIndexSelectionPrompt(o, o->b7e, fl);
            o->st = 2;
            return 0;
        }
        break;
    case 0x11:
        if (o->fd0 != 0) {
            o->b7e = 0;
            break;
        }
        return 0;
    case 2:
        gUiWindows.f38 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
