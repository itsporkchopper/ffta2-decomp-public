#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[2];
    u16 f6;
    u8 pad8[4];
    u8 fc[0x448];
    s32 f454;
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
    u32 b0 : 1;
} F;

typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 f7d;
    u8 pad7e[2];
    s32 b0 : 1;
    u8 pad84[0x10];
    s32 f94;
    s32 f98;
    s32 f9c;
    s32 fa0;
    s32 fa4;
} S;

extern H gMenuWidgetGridContentFlowObject;
extern u8 gMenuWidgetGridContentItemSelectionLayoutKeyStorage[];

extern void MenuWidget_BuildGridContentChoiceAvailability(void *);
extern s32 MenuWidget_CreateValueChoiceHost(u8, void *);
extern void MenuWidget_RequestValueChoiceHostClose(s32);
extern void MenuWidget_Dismiss(s32);
extern s32 MenuWidget_CreateListSelectionHost(u8, void *, s32);
extern s32 ResourceLoad_GetFilePayloadByKey(s32, void *);
extern s32 ItemSelect_CreateWindow(s32, s32);
extern s32 MenuWidget_CreateIndexedMessageHost(u8);
extern void MenuWidget_CloseTree(s32);
extern void ItemSelect_RequestCloseTree(s32);
extern void MenuWidget_RequestIndexedMessageHostClose(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 MenuWidget_CanStepCompositeListSelection(S *);
extern s32 MenuWidget_CreateCompositeMenu(u8, u16, void *, s32);
extern s32 MenuWidget_CreateEntryGrid(void *, s32);
extern void MenuWidget_SetVariantSelector(s32);
extern void MenuWidget_RequestGridDetailsHidden(s32, s32);
extern void MenuWidget_RequestGridObjectTreeClose(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);

s32 MenuWidget_EnterGridContentFlowState(S *s, u32 st)
{
    F b9;
    F b13;
    s32 v;
    if (s == 0) return 0;
    if (s->f7c == st) return 1;
    switch (st) {
    case 2:
    case 3:
        MenuWidget_BuildGridContentChoiceAvailability(&s->pad84);
        s->f94 = MenuWidget_CreateValueChoiceHost(gMenuWidgetGridContentFlowObject.f8->f0, &s->pad84);
        break;
    case 5:
        MenuWidget_RequestValueChoiceHostClose(s->f94);
        break;
    case 6:
        if (s->f98 != 0) {
            MenuWidget_Dismiss(s->f98);
        }
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            { G *g = gMenuWidgetGridContentFlowObject.f8; if (g->f0 == 0) v = 2; else v = 5; g->f2 = v; }
            s->f98 = MenuWidget_CreateListSelectionHost(gMenuWidgetGridContentFlowObject.f8->f2, gMenuWidgetGridContentFlowObject.f8->fc, gMenuWidgetGridContentFlowObject.f8->f454);
            break;
        case 1:
            s->f98 = ItemSelect_CreateWindow(ResourceLoad_GetFilePayloadByKey(s->fa4, gMenuWidgetGridContentItemSelectionLayoutKeyStorage), 0);
            break;
        case 2:
            { G *g = gMenuWidgetGridContentFlowObject.f8; v = g->f0 == 5 ? 0 : (v = 0, 1); g->f2 = v; }
            s->f98 = MenuWidget_CreateIndexedMessageHost(gMenuWidgetGridContentFlowObject.f8->f2);
            break;
        case 3:
        case 4:
            return 0;
        }
        break;
    case 8:
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            MenuWidget_CloseTree(s->f98);
            break;
        case 1:
            ItemSelect_RequestCloseTree(s->f98);
            break;
        case 2:
            MenuWidget_RequestIndexedMessageHostClose(s->f98);
            break;
        case 3:
        case 4:
            return 0;
        }
        break;
    case 9:
    case 18:
        if (s->f9c != 0) {
            MenuWidget_Dismiss(s->f9c);
        }
        MI_CpuFill8(&b9, 0, 4);
        if (MenuWidget_CanStepCompositeListSelection(s) != 0) {
            b9.b0 = 1;
        }
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            s->f9c = MenuWidget_CreateCompositeMenu(gMenuWidgetGridContentFlowObject.f8->f3, gMenuWidgetGridContentFlowObject.f8->f6, &b9, gMenuWidgetGridContentFlowObject.f8->f45c);
            break;
        case 1:
        case 2:
            return 0;
        case 3:
            s->f9c = MenuWidget_CreateCompositeMenu(gMenuWidgetGridContentFlowObject.f8->f3, gMenuWidgetGridContentFlowObject.f8->f6, &b9, gMenuWidgetGridContentFlowObject.f8->f45c);
            break;
        case 4:
            return 0;
        }
        break;
    case 11:
    case 20:
        switch (gMenuWidgetGridContentFlowObject.f8->f1) {
        case 0:
            MenuWidget_CloseTree(s->f9c);
            break;
        case 1:
        case 2:
            return 0;
        case 3:
            MenuWidget_CloseTree(s->f9c);
            break;
        case 4:
            return 0;
        }
        break;
    case 12:
        s->fa0 = MenuWidget_CreateEntryGrid(0, gMenuWidgetGridContentFlowObject.f8->f468);
        break;
    case 13:
        MI_CpuFill8(&b13, 0, 4);
        b13.b0 = 1;
        MenuWidget_SetVariantSelector(1);
        s->fa0 = MenuWidget_CreateEntryGrid(&b13, gMenuWidgetGridContentFlowObject.f8->f468);
        break;
    case 16:
        MenuWidget_RequestGridDetailsHidden(s->fa0, 1);
        break;
    case 17:
        MenuWidget_RequestGridDetailsHidden(s->fa0, 0);
        break;
    case 15:
        MenuWidget_RequestGridObjectTreeClose(s->fa0);
        break;
    case 21:
        if (s->b0 != 0) {
            s32 m = 3;
            if (s->f7d == 2) m = 1;
            Graphics_RequestScreenFade(1, m, 0x10, 0);
        }
        MenuWidget_RequestValueChoiceHostClose(s->f94);
        break;
    case 24:
        break;
    }
    s->f7c = st;
    return 1;
}
