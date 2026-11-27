#include "types.h"

typedef struct En { u8 type; u8 pad[3]; u32 p; } En;
typedef struct O {
    u8 pad0[0x78];
    u32 f78;
    u8 pad7c[0x88 - 0x7c];
    u32 tab[5];
    En *f9c;
    u8 fa0;
    u8 fa1;
    u8 fa2;
    u8 fa3;
    s32 fa4;
    u32 b0 : 1;
    s32 b1 : 1;
    u32 b2 : 1;
    s32 b3 : 1;
    u32 rest : 28;
} O;

typedef struct C11 {
    u8 b0; u8 pad1[3];
    u32 fn;
    u32 w8;
    s16 hc; s16 pade;
    u32 w10;
} C11;
typedef struct A11 { u32 a; u32 b; O *o; } A11;
typedef struct C15 { u8 b0; u8 pad1; u16 h2; } C15;
typedef struct C23 { u32 w0; u16 h4; u16 h6; } C23;

extern u32 UiSequence_StepPositionAndOpacity(O *o, u32 p);
extern u32 UiSequence_StepOpacityFadeIn(O *o, u32 p);
extern u32 UiSequence_StepOpacityFadeOut(O *o, u32 p);
extern u32 Pad_GetPressed();
extern u32 Touch_GetFlags();
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern void UiObj_HideTree(O *o);
extern void UiObj_RequestDestroy(O *o);
extern void UiObj_SetDrawPriority(u32 h, s32 v);
extern void UiSequence_RequestAdvance(u32 h);
extern BOOL UiWindow_IsRequestComplete(u32 h);
extern void UiWindow_DestroyRequest(u32 h);
extern u32 UiWindow_QueryRequestLifecycleCode(u32 h);
extern u32 MenuGraphics_GetSubDisplayMessageTransitionState();
extern u32 MenuGraphics_StartSubDisplayMessageTransition(u32 v);
extern u32 MenuGraphics_GetUpperSubDisplayTextTransitionState();
extern void MenuGraphics_StartUpperSubDisplayTextTransition(u32 v);
extern u32 MenuGraphics_PollLowerSubDisplayTextTransition();
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u32 v);
extern void UiWindow_SetResourceRequestPaused(u32 h, u32 v);
extern void UiWindow_SetResourceRequestLoopRange(u32 h, void *p);
extern void SndPlayer_Start(void *p, u32 v);
extern void SndPlayer_FadeVolume(u32 a, u32 b, u32 c);
extern const u32 gUiSequenceCommonSoundBankMasks[];
extern u32 Sound_HasCommonBank(u32 v);
extern void Sound_PlayMenuEffect(u32 v);
extern void Sound_PlayBattleEffect(u32 v);
extern void Sound_PlayMenuExtEffect(u32 v);
extern void Sound_PlayMenuHenseiEffect(u32 v);
extern void Graphics_RequestScreenFade(u32 a, u32 b, s32 c, u32 d);

u32 UiSequence_ProcessCommands(O *o)
{
    En *e;
    u32 r6;
    u32 i;
    u32 n;
    u32 type;
    u8 pr[2];
    r6 = 0;
    if (o->f9c == 0) return 1;
    n = o->fa0;
    if (n == 0) return 1;
    i = o->fa2;
    if (i == n) return 1;
top:
    e = &o->f9c[i];
    type = e->type;
    switch (type) {
    case 1: {
        u32 p = e->p;
        if (o->b3 == 0) {
            o->fa4 = 0;
            o->b3 = 1;
        }
        r6 = UiSequence_StepPositionAndOpacity(o, p);
        break;
    }
    case 2:
        if (o->b3 == 0) {
            o->fa4 = 0;
            o->b3 = 1;
        }
        r6 = UiSequence_StepOpacityFadeIn(o, e->p);
        break;
    case 3:
        if (o->b3 == 0) {
            o->fa4 = 0;
            o->b3 = 1;
        }
        r6 = UiSequence_StepOpacityFadeOut(o, e->p);
        break;
    case 5:
        if (o->b3 == 0) {
            o->fa4 = 0;
            o->b3 = 1;
        }
        if (o->fa4 >= (s32)e->p) {
            r6 = 1;
        } else {
            o->fa4 = o->fa4 + 1;
        }
        break;
    case 6: {
        u32 t = Pad_GetPressed();
        if (e->p & t) r6 = 1;
        t = Touch_GetFlags();
        if (t & 2) r6 = 1;
        break;
    }
    case 7: {
        u32 x = e->p;
        u32 mask = (u16)x;
        u16 lim = (s32)x >> 16;
        u32 held = Pad_GetPressed();
        u32 st = Touch_GetFlags();
        if (o->b3 == 0) {
            o->fa4 = 0;
            o->b3 = 1;
        }
        if ((u32)o->fa4 >= lim) {
            r6 = 1;
            break;
        }
        o->fa4 = o->fa4 + 1;
        if (st & 2) {
            if (Touch_GetPos(&pr[1], &pr[0]) != 0) held = (u16)mask;
        }
        if (held & mask) r6 = 1;
        break;
    }
    case 8:
        if (o->b1 != 0) r6 = 1;
        break;
    case 9:
        UiObj_HideTree(o);
        if (o != 0) o->f78 |= 0x80;
        r6 = 1;
        o->fa3 = 0x80;
        break;
    case 10:
        UiObj_RequestDestroy(o);
        if (o != 0) o->f78 |= 0x80;
        r6 = 1;
        o->fa3 = 0x80;
        break;
    case 11: {
        C11 *p = (C11 *)e->p;
        if (p != 0 && o->tab[p->b0] == 0) {
            A11 a;
            a.a = (u32)p + 8;
            a.b = p->w10;
            a.o = o;
            o->tab[p->b0] = ((u32 (*)(A11 *))p->fn)(&a);
            if (o->tab[p->b0] != 0 && p->hc != 0)
                UiObj_SetDrawPriority(o->tab[p->b0], (s16)(p->hc + 100));
        }
        r6 = 1;
        break;
    }
    case 12:
        if (o->tab[e->p] != 0) UiSequence_RequestAdvance(o->tab[e->p]);
        r6 = 1;
        break;
    case 13:
        if (o->tab[e->p] != 0) {
            if (UiWindow_IsRequestComplete(o->tab[e->p]) == 0) break;
            UiWindow_DestroyRequest(o->tab[e->p]);
            r6 = 1;
            o->tab[e->p] = 0;
        } else {
            r6 = 1;
        }
        break;
    case 14: {
        u32 x = e->p;
        u16 want = (s32)x >> 16;
        if (o->tab[(u16)x] != 0) {
            if (want == UiWindow_QueryRequestLifecycleCode(o->tab[(u16)x])) r6 = 1;
        } else {
            r6 = 1;
        }
        break;
    }
    case 15: {
        C15 *p = (C15 *)e->p;
        switch (p->b0) {
        case 0:
            if (MenuGraphics_GetSubDisplayMessageTransitionState() == 0) MenuGraphics_StartSubDisplayMessageTransition(0);
            break;
        case 1:
            if (MenuGraphics_GetUpperSubDisplayTextTransitionState() == 0) MenuGraphics_StartUpperSubDisplayTextTransition(p->h2);
            break;
        case 2:
            if (MenuGraphics_PollLowerSubDisplayTextTransition() == 0) MenuGraphics_StartLowerSubDisplayTextTransition(p->h2);
            break;
        }
        r6 = 1;
        break;
    }
    case 16:
        switch (e->p) {
        case 0:
            if (MenuGraphics_GetSubDisplayMessageTransitionState() == 2) r6 = 1;
            break;
        case 1:
            if (MenuGraphics_GetUpperSubDisplayTextTransitionState() == 2) r6 = 1;
            break;
        case 2:
            if (MenuGraphics_PollLowerSubDisplayTextTransition() == 2) r6 = 1;
            break;
        default:
            r6 = 1;
            break;
        }
        break;
    case 17:
    case 18:
        if (o->tab[e->p] != 0) UiWindow_SetResourceRequestPaused(o->tab[e->p], type == 0x11);
        r6 = 1;
        break;
    case 19: {
        u32 *p = (u32 *)e->p;
        if (p != 0) {
            if (o->tab[p[0]] != 0) UiWindow_SetResourceRequestLoopRange(o->tab[p[0]], p + 1);
        }
        r6 = 1;
        break;
    }
    case 20:
        if (o->tab[e->p] != 0) UiWindow_SetResourceRequestLoopRange(o->tab[e->p], 0);
        r6 = 1;
        break;
    case 21:
        if (e->p != 0) SndPlayer_Start((void *)e->p, 0);
        r6 = 1;
        break;
    case 22: {
        u32 x = e->p;
        u16 lo = x;
        u16 idx = (s32)x >> 16;
        r6 = 1;
        if (Sound_HasCommonBank(gUiSequenceCommonSoundBankMasks[idx]) != 0) {
            switch (idx) {
            case 0: Sound_PlayMenuEffect(lo); break;
            case 1: Sound_PlayBattleEffect(lo); break;
            case 2: Sound_PlayMenuExtEffect(lo); break;
            case 3: Sound_PlayMenuHenseiEffect(lo); break;
            }
        }
        break;
    }
    case 23: {
        C23 *p = (C23 *)e->p;
        if (p != 0) SndPlayer_FadeVolume(p->w0, p->h6, p->h4);
        r6 = 1;
        break;
    }
    case 24: {
        s32 x = e->p;
        u32 t = (u16)(x >> 16);
        u32 t2 = (u16)t;
        Graphics_RequestScreenFade(x & 0xff, (x >> 8) & 0xff, (s16)t2, 0);
        r6 = 1;
        break;
    }
    default:
        break;
    }
    if (r6 != 0) {
        o->fa2 = o->fa2 + 1;
        r6 = 0;
        o->b3 = 0;
        i = o->fa2;
        n = o->fa0;
        if (i != n) goto top;
        return 1;
    }
    return 0;
}
