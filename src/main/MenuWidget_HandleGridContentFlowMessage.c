#include "types.h"

typedef struct { u32 f0; } M;
typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 f7d;
    u8 pad2[2];
    u32 f80;
    u8 pad3[0x94 - 0x84];
    u32 f94;
    u32 f98;
    u32 f9c;
    u32 fa0;
    u32 fa4;
} S;
typedef struct { u8 f0; u8 pad; u8 pad2[4]; u16 f6; } G;
typedef struct { void *f0; u32 f4; G *f8; } H;

extern H gMenuWidgetGridContentFlowObject;
extern u8 gMenuWidgetGridContentFlowLoadDescriptors[];
extern u32 ResourceLoad_Start(void *, u32, void *);
extern void UiObj_SetRect(S *, s32, s32, u32, u32);
extern void MenuWidget_SetResourceSource(u32);
extern void MenuWidget_SetEntryFlowMode(u32);
extern void ItemSelect_SetSelectionConfirmationSuppressed(u32);
extern void MenuWidget_RefreshAllEntryConditionStates(void);
extern void UiObj_ShowTree(S *);
extern s32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32);
extern void MenuWidget_EnterGridContentFlowState(S *, u32);
extern u32 MenuWidget_ProcessGridContentFlowState(void);
extern void UiObj_Destroy(u32);
extern void MenuWidget_Dismiss(u32);
extern void ResourceLoad_RequestDestroy(u32);
extern s32 Stub_ReturnZero(S *, u32);

static inline void fr(u32 x)
{
    if (x != 0) UiObj_Destroy(x);
}

s32 MenuWidget_HandleGridContentFlowMessage(S *self, M *msg)
{
    switch (msg->f0) {
    case 1:
        self->f7d = 0;
        self->f80 = 0;
        self->f94 = 0;
        self->f98 = 0;
        self->f9c = 0;
        self->fa0 = 0;
        self->fa4 = ResourceLoad_Start(gMenuWidgetGridContentFlowLoadDescriptors, 0x17, self);
        self->f7c = 1;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        MenuWidget_SetResourceSource(1);
        MenuWidget_SetEntryFlowMode(0);
        ItemSelect_SetSelectionConfirmationSuppressed(1);
        gMenuWidgetGridContentFlowObject.f0 = self;
        break;
    case 7:
        MenuWidget_RefreshAllEntryConditionStates();
        UiObj_ShowTree(self);
        break;
    case 5: {
        u32 k = 2;
        if (gMenuWidgetGridContentFlowObject.f8->f6 != 0) {
            if (MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(gMenuWidgetGridContentFlowObject.f8->f6) != 0) {
                if (gMenuWidgetGridContentFlowObject.f8->f0 == 0) k = 6; else k = 0xc;
            } else {
                if (gMenuWidgetGridContentFlowObject.f8->f0 == 0) k = 9; else k = 0xd;
            }
        }
        MenuWidget_EnterGridContentFlowState(self, k);
        break;
    }
    case 8: {
        u32 r = MenuWidget_ProcessGridContentFlowState();
        if (r != 0) MenuWidget_EnterGridContentFlowState(self, r);
        break;
    }
    case 2:
        if (self->f94 != 0) {
            fr(self->f94);
            self->f94 = 0;
        }
        if (self->f98 != 0) {
            MenuWidget_Dismiss(self->f98);
            self->f98 = 0;
        }
        if (self->f9c != 0) {
            MenuWidget_Dismiss(self->f9c);
            self->f9c = 0;
        }
        ResourceLoad_RequestDestroy(self->fa4);
        gMenuWidgetGridContentFlowObject.f0 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
