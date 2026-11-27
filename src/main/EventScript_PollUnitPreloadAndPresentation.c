#include "types.h"

typedef struct { u32 f0; } R;
extern u8 gEventScriptScenePresentationState;
extern s32 MenuGraphics_PollUnitResourcePreload(void);
extern R *SaveData_GetSecondaryBlockThunk(void);
extern void BattleVisual_StartUnitPresentationTask(s32 a, s32 b);
extern s32 BattleVisual_IsPresentationTaskIdle(void);

s32 EventScript_PollUnitPreloadAndPresentation(void)
{
    R *r;

    switch (gEventScriptScenePresentationState) {
    case 0:
        if (MenuGraphics_PollUnitResourcePreload() != 0) {
            r = SaveData_GetSecondaryBlockThunk();
            r->f0 &= ~0x100;
            BattleVisual_StartUnitPresentationTask(1, 0);
            gEventScriptScenePresentationState = 1;
        }
        break;
    case 1:
        if (BattleVisual_IsPresentationTaskIdle() != 0) {
            gEventScriptScenePresentationState = 2;
            return 1;
        }
        break;
    }
    return 0;
}
