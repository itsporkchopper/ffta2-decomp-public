#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; u16 h4; } T;
typedef struct {
    u8 pad0[0x80];
    u8 b80;
    u8 pad81[3];
    u32 f84;
    u8 pad88[0x40];
    void *fc8;
} O;
extern struct { u32 pad; T *p; } gMenuWidgetTimedEntryFlowState;
extern s32 MenuWidget_AdvanceTimedMessageHostPage(void *);
extern void MenuWidget_StartEntryGroupDayCountdownThunk(u32, u32);
extern void MenuWidget_ClearEntryGroupMappingsAndResetCountdownThunk(u32);
extern s32 SaveData_GetFlag(s32);
extern s32 MenuWidget_IsPackedChoiceAvailableWithoutEntryReference();
extern void UiWindow_RequestDefaultNumericWindowClose(void);
static inline s32 flag(void) { return SaveData_GetFlag(0x39) != 0; }
s32 MenuWidget_AdvanceTimedMessageAndApplyActions(O *o)
{
    u32 r = 0;
    T *p;
    if (MenuWidget_AdvanceTimedMessageHostPage(o->fc8) == 0) return r;
    p = gMenuWidgetTimedEntryFlowState.p;
    switch (p->b3) {
    case 3:
        if (o->b80 == 0) MenuWidget_StartEntryGroupDayCountdownThunk(p->h4, r);
        r = 1;
        break;
    case 4:
        MenuWidget_ClearEntryGroupMappingsAndResetCountdownThunk(p->h4);
        r = 1;
        break;
    }
    if (flag()) {
        if (gMenuWidgetTimedEntryFlowState.p->b0 == 1) {
            if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference() == 0) {
                o->f84 |= 4;
                r = 1;
            }
        }
    }
    if (r != 0) UiWindow_RequestDefaultNumericWindowClose();
    return 1;
}
