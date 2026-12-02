#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
u32 *Map_GetSavedAnimationStateByIndex(s32 stateIndex) {
    u32 *animationStates = SaveData_GetSecondaryBlockThunk()->mapAnimationStates;
    if (stateIndex < 0) stateIndex = 0;
    else if (stateIndex > 0x3f) stateIndex = 0x3f;
    return animationStates + stateIndex;
}
