#include "types.h"

typedef struct {
    u8 pad[0xc4];
    u32 flags;
} X;

typedef struct {
    u8 pad[0x7c];
    X *f7c;
    u8 *f80;
    u8 pad2[0x8c - 0x84];
    u8 f8c[0x1d2 - 0x8c];
    u16 f1d2;
    u8 pad3[2];
    s8 f1d6;
    u8 f1d7;
} O;

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
} M;

extern void ItemMenu_InitializeAbilityPreview(O *o);
extern void ItemMenu_RebuildAbilityPreview(O *o);
extern u32 ItemMenu_HandleAbilityPreviewControlEvent(O *o, M *m);
extern void HitRects_Register();
extern void HitRects_Unregister();
extern void UiObj_SetHitTestEnabled();
extern s32 HelpWindow_IsReady();
extern s32 HelpWindow_IsClosed();
extern void HelpWindow_RequestClose();
extern void UiTextPanel_HideById();
extern void Mem_Free();
extern s32 Pad_GetPressed();
extern s32 Pad_GetRepeat();
extern s32 Pad_GetHeld();
extern s32 Touch_GetFlags();
extern s32 UiTextPanel_GetTouchStateById();
extern s32 UiList_HandleInput();
extern void Sound_PlayMenuEffect();
extern void UiList_SendIndexedControlEvent();
extern void UiObj_RequestDestroy();
extern u32 Stub_ReturnZero();

u32 ItemMenu_HandleAbilityPreviewMessage(O *o, M *m)
{
    switch (m->f0) {
    case 1:
        ItemMenu_InitializeAbilityPreview(o);
        o->f1d2 = m->f0;
        break;
    case 3:
        ItemMenu_RebuildAbilityPreview(o);
        o->f1d2 = m->f0;
        break;
    case 5:
        HitRects_Register(o->f8c);
        UiObj_SetHitTestEnabled(o->f7c, 1);
        o->f1d2 = m->f0;
        break;
    case 4:
        HitRects_Unregister(o->f8c);
        if (HelpWindow_IsReady() != 0) {
            HelpWindow_RequestClose();
            o->f1d6 = 6;
        }
        UiObj_SetHitTestEnabled(o->f7c, 0);
        UiTextPanel_HideById(0x48);
        o->f1d2 = m->f0;
        break;
    case 6:
        if (o->f80 != 0) {
            Mem_Free(o->f80);
            o->f80 = 0;
        }
        o->f1d2 = m->f0;
        break;
    case 12: {
        s32 a = Pad_GetPressed();
        s32 b = Pad_GetRepeat();
        s32 c = Pad_GetHeld();
        s32 d = Touch_GetFlags();
        if (d & 2) {
            if (UiTextPanel_GetTouchStateById(0x48) == 3) {
                a = 0x800;
            } else if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                a = 0x100;
            }
        }
        if (UiList_HandleInput(o->f7c, a, b, c, d) == 0) {
            if (a & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(o->f7c, 0x8003);
                if (o->f7c != 0) o->f7c->flags &= ~0x20;
            } else if (a & 0x100) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(o->f7c, 0x8002);
            }
        }
        break;
    }
    case 8:
        if (o->f1d6 != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                o->f1d6 = 0;
            }
        }
        if (o->f1d6 == 0) {
            if (o->f7c != 0) o->f7c->flags |= 0x20;
        }
        if (o->f1d7 == 0) {
            if (o->f7c != 0) o->f7c->flags &= ~0x20;
        }
        break;
    case 13:
        switch (m->f4 - 0x8000) {
        case 0:
        case 3:
            o->f1d6 = ItemMenu_HandleAbilityPreviewControlEvent(o, m);
            break;
        case 1:
            return 1;
        case 2:
            UiObj_RequestDestroy();
            break;
        }
        break;
    case 2:
        o->f1d2 = m->f0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
