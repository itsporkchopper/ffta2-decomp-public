#include "types.h"

extern u8 gEventScriptScenePresentationState;
extern s32 MsgGroup_GetLoadState(s32 a);
extern void Msg_LoadGroup(s32 a, s32 b, s32 c);
extern s32 MsgGroup_PollAllPendingLoads(void);
extern s32 SaveData_GetSelectedMessageIndex(void);
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u16 a);
extern s32 MenuGraphics_PollLowerSubDisplayTextTransition(void);
extern void MsgGroup_Unload(s32 a);

s32 EventScript_PollLowerSubDisplayMessagePresentation(void)
{
    switch (gEventScriptScenePresentationState) {
    case 0:
        if (MsgGroup_GetLoadState(0xf) == 0) {
            Msg_LoadGroup(5, 0xf, 1);
            gEventScriptScenePresentationState = 1;
        } else {
            gEventScriptScenePresentationState = 2;
        }
        break;
    case 1:
        if (MsgGroup_PollAllPendingLoads() != 0) {
            gEventScriptScenePresentationState = 2;
        }
        break;
    case 2:
        MenuGraphics_StartLowerSubDisplayTextTransition(SaveData_GetSelectedMessageIndex() + 0x298 + 0x3800);
        gEventScriptScenePresentationState = 3;
        break;
    case 3:
        if (MenuGraphics_PollLowerSubDisplayTextTransition() == 2) {
            MsgGroup_Unload(0xf);
            gEventScriptScenePresentationState = 4;
            return 1;
        }
        break;
    }
    return 0;
}
