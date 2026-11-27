#include "types.h"
typedef struct {
    u8 p0[2]; u8 b2; u8 p3; u16 h4; u8 p6[0x45c - 6]; u32 f45c;
} Q;
extern struct { u8 *p; Q *q; } gMenuWidgetTimedEntryFlowState;
extern const u8 gMenuWidgetTimedEntryFlowLoadDescriptors[];
extern void ResourceHeap_Shutdown(void);
extern void ResourceHeap_InitCompactLayout(void);
extern void ResourceHeap_InitDefaultLayout(void);
extern u32 ResourceLoad_Start(const u8 *, s32, u8 *);
extern void ResourceLoad_RequestDestroy(u32);
extern void UiObj_SetRect(u8 *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(u8 *, s32);
extern void UiObj_ShowTree(u8 *);
extern void UiObj_Destroy(u32);
extern void MenuWidget_SetResourceSource(s32);
extern void MenuWidget_SetVariantSelector(s32);
extern void MenuWidget_SetEntryFlowMode(s32);
extern void MenuWidget_Dismiss(u32);
extern void MenuWidget_RefreshAllEntryConditionStates(void);
extern s32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32);
extern s32 SaveData_GetFlag(s32);
extern void MenuWidget_InitializeHostChoiceSelection(u8 *);
extern void MenuWidget_EnterTimedEntryFlowState(u8 *, s32);
extern s32 MenuWidget_ProcessTimedEntryFlowState(u8 *);
static inline BOOL chk39(void) { return SaveData_GetFlag(0x39) != 0; }
s32 MenuWidget_HandleTimedEntryFlowMessage(u8 *self, u32 *msg)
{
    s32 r5;
    s32 t;
    switch (*msg) {
    case 1:
        ResourceHeap_Shutdown();
        ResourceHeap_InitCompactLayout();
        self[0x81] = 0;
        self[0x82] = 0;
        *(u32 *)(self + 0x84) = 0;
        *(u32 *)(self + 0xc8) = 0;
        *(u32 *)(self + 0xcc) = 0;
        *(u32 *)(self + 0xd0) = 0;
        *(u32 *)(self + 0xd4) = 0;
        *(u32 *)(self + 0xd8) = 0;
        *(u32 *)(self + 0xdc) = 0;
        *(u32 *)(self + 0xe0) = ResourceLoad_Start(gMenuWidgetTimedEntryFlowLoadDescriptors, 0x14, self);
        self[0x7c] = 1;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        MenuWidget_SetResourceSource(0);
        MenuWidget_SetVariantSelector(0);
        MenuWidget_SetEntryFlowMode(1);
        gMenuWidgetTimedEntryFlowState.p = self;
        break;
    case 7:
        if (gMenuWidgetTimedEntryFlowState.q->h4 == 0) MenuWidget_RefreshAllEntryConditionStates();
        UiObj_ShowTree(self);
        break;
    case 5:
        r5 = 2;
        if (chk39()) {
            r5 = 4;
        } else if (gMenuWidgetTimedEntryFlowState.q->h4 != 0) {
            if (MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(gMenuWidgetTimedEntryFlowState.q->h4) != 0) {
                Q *q = gMenuWidgetTimedEntryFlowState.q;
                t = q->b2;
                if (t != 1 && t != 2) {
                    if (t == 4) r5 = 8;
                } else {
                    r5 = 0xe;
                }
                q->f45c = 0;
            } else {
                r5 = 0xb;
            }
        }
        if (r5 != 2) MenuWidget_InitializeHostChoiceSelection(self);
        MenuWidget_EnterTimedEntryFlowState(self, r5);
        break;
    case 8:
        t = MenuWidget_ProcessTimedEntryFlowState(self);
        if (t != 0) MenuWidget_EnterTimedEntryFlowState(self, t);
        break;
    case 2:
        if (*(u32 *)(self + 0xc8) != 0) {
            if (*(u32 *)(self + 0xc8) != 0) UiObj_Destroy(*(u32 *)(self + 0xc8));
            *(u32 *)(self + 0xc8) = 0;
        }
        if (*(u32 *)(self + 0xcc) != 0) {
            if (*(u32 *)(self + 0xcc) != 0) UiObj_Destroy(*(u32 *)(self + 0xcc));
            *(u32 *)(self + 0xcc) = 0;
        }
        if (*(u32 *)(self + 0xd0) != 0) {
            MenuWidget_Dismiss(*(u32 *)(self + 0xd0));
            *(u32 *)(self + 0xd0) = 0;
        }
        if (*(u32 *)(self + 0xd4) != 0) {
            MenuWidget_Dismiss(*(u32 *)(self + 0xd4));
            *(u32 *)(self + 0xd4) = 0;
        }
        ResourceLoad_RequestDestroy(*(u32 *)(self + 0xe0));
        gMenuWidgetTimedEntryFlowState.p = 0;
        ResourceHeap_Shutdown();
        ResourceHeap_InitDefaultLayout();
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
