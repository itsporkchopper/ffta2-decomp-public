#include "types.h"
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } P;
typedef struct { s32 type; u8 *p; u32 id; } M;
typedef struct { u8 pad[0x18]; u32 f18; u32 f1c; u8 pad2[8]; u32 f28; u32 f2c; } D;
typedef struct { u8 pad[0x7c]; u32 f7c; u8 b80; u8 pad1[0x22]; u8 ba3; u8 pad2[4]; u32 fa8; u8 pad3[8]; s32 fb4; u8 pad4[0x20]; u32 fd8; } O;
typedef struct { s32 b0:1; s32 b1:1; s32 pad:5; s32 b7:1; s32 b8:1; } Fl;
typedef struct { u16 h[8]; } Tab;
typedef struct { u8 a; u8 b; u8 pad[2]; void *p; } S;
extern const u8 gUiWindowSegmentedTextTransitionPreset[];
extern void UiWindow_ResetRequestState();
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 ResourceLoad_Start(S *s, s32 a, void *o);
extern P *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void UiWindow_SetSegmentedTextVariant(O *o, u32 a, u32 b);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(void *o, void *t);
extern void UiObj_SetVisible(void *o, s32 a);
extern void UiObj_InstallPairedRectListDrawCallback(O *o);
extern void Sound_PlayMenuExtEffect(s32 a);
extern void UiObj_ShowTree(O *o);
extern void UiObj_HideTree(O *o);
extern void ResourceLoad_RequestDestroy(u32 a);
s32 UiWindow_HandleSegmentedTextRequest(O *o, M *m)
{
    Tab tab;
    S s;
    D *d;
    P *p;
    u32 id;
    u32 f;
    switch (m->type) {
    case 1:
        d = (D *)m->p;
        UiWindow_ResetRequestState();
        MI_CpuCopy8(d, (u8 *)o + 0xc0, 0x18);
        o->b80 = 0x85;
        o->f7c = d->f2c;
        if (*(u32 *)((u8 *)o + 0xc8) != 0) {
            MI_CpuCopy8((void *)d->f28, (u8 *)o + 0xb8, 8);
            s.a = 5;
            s.b = 0xff;
            s.p = (u8 *)o + 0xb8;
            o->fd8 = ResourceLoad_Start(&s, 1, o);
        } else {
            o->fd8 = 0;
            o->fa8 |= 0x100;
        }
        id = m->id;
        if (o == 0) p = 0;
        else p = UiElements_BuildFromLayout((u8 *)o + 0x24, id, 0, o);
        UiWindow_SetSegmentedTextVariant(o, d->f18, d->f1c);
        UiObj_SetRect(o, p->h4, p->h6, p->h8, p->ha);
        tab = *(Tab *)gUiWindowSegmentedTextTransitionPreset;
        UiObj_ConfigureTransitions(o, &tab);
        UiObj_SetVisible(o, 0);
        o->fa8 |= 0x80;
        break;
    case 7:
        UiObj_InstallPairedRectListDrawCallback(o);
        o->fa8 |= 0x100;
        break;
    case 5:
        o->ba3 = 2;
        break;
    case 8:
        if (((Fl *)&o->fa8)->b7) {
            if (((Fl *)&o->fa8)->b8 == 0) break;
            Sound_PlayMenuExtEffect(o->fb4 != 0 ? 0x16 : 0x17);
            UiObj_ShowTree(o);
            o->fa8 &= ~0x80;
        }
        if (o->ba3 == 2 && ((Fl *)&o->fa8)->b1) {
            UiObj_HideTree(o);
            o->ba3 = 3;
        }
        break;
    case 6:
        o->ba3 = 0x80;
        break;
    case 2:
        if (o->fd8 != 0) {
            ResourceLoad_RequestDestroy(o->fd8);
            o->fd8 = 0;
        }
        break;
    }
    return 0;
}
