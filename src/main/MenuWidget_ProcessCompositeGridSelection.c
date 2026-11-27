#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f6;
    u16 f4pad;
} X;

typedef struct {
    u8 f0;
    u8 pad1[2];
    u8 f3;
    u8 f4;
    u8 pad5;
    u16 f6;
    u8 pad8[0x450];
    s32 f458;
    s32 f45c;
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
    u8 pad84[0x18];
    s32 f9c;
    s32 fa0;
} S;

typedef struct {
    u8 a;
    u8 b;
    u16 c;
} T;

extern H gMenuWidgetGridContentFlowObject;

extern s32 MenuWidget_TryReadContentSelectionResult(s32, T *);
extern void MenuWidget_TryCopyCompositePageSelection(s32, void *);
extern void MenuWidget_RequestGridObjectTreeClose(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern s32 MenuWidget_CanProcessEntryGridInput(s32);
extern s32 MenuWidget_IsCompositeContentRefreshIdle(s32);
extern void MenuWidget_SetCompositeInputEnabled(s32, s32);
extern s32 MenuWidget_CanChangeCompositeEntry(s32);
extern u32 MenuWidget_ReadGridEntryCycleInput(S *);
extern s32 MenuWidget_GetEntryGridDisplayCode(s32, u32);
extern void MenuWidget_ReconfigureCompositeMenu(s32, s32, u32, void *);
extern void MenuWidget_TrySelectGridEntryById(s32, u32);
extern void Sound_PlayMenuEffect(s32);

s32 MenuWidget_ProcessCompositeGridSelection(S *s)
{
    T t;
    u16 buf;
    u32 r6;
    s32 r5;
    if (MenuWidget_TryReadContentSelectionResult(s->f9c, &t) != 0) {
        gMenuWidgetGridContentFlowObject.f8->f4 = t.a;
        gMenuWidgetGridContentFlowObject.f8->f3 = t.b;
        gMenuWidgetGridContentFlowObject.f8->f6 = t.c;
        MenuWidget_TryCopyCompositePageSelection(s->f9c, (u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x458);
        if (t.a == 5) {
            gMenuWidgetGridContentFlowObject.f8->f45c = (s32)((u8 *)gMenuWidgetGridContentFlowObject.f8 + 0x458);
            MenuWidget_RequestGridObjectTreeClose(s->fa0);
            s->f7d = 1;
            Graphics_RequestScreenFade(1, 3, 0x10, 0);
        } else {
            gMenuWidgetGridContentFlowObject.f8->f45c = 0;
        }
        return 0x14;
    }
    if (MenuWidget_CanProcessEntryGridInput(s->fa0) == 0) return 0;
    if (s->b1 != 0) {
        if (MenuWidget_IsCompositeContentRefreshIdle(s->f9c) == 0) return 0;
        MenuWidget_SetCompositeInputEnabled(s->f9c, 1);
        s->b1 = 0;
    } else {
        if (MenuWidget_CanChangeCompositeEntry(s->f9c) == 0) return 0;
        r6 = MenuWidget_ReadGridEntryCycleInput(s);
        if (r6 == 0xffff) return 0;
        MenuWidget_TryCopyCompositePageSelection(s->f9c, &buf);
        r5 = MenuWidget_GetEntryGridDisplayCode(s->fa0, r6);
        MenuWidget_SetCompositeInputEnabled(s->f9c, 0);
        MenuWidget_ReconfigureCompositeMenu(s->f9c, r5, r6, &buf);
        s->b1 = 1;
        MenuWidget_TrySelectGridEntryById(s->fa0, r6);
        Sound_PlayMenuEffect(8);
    }
    return 0;
}
