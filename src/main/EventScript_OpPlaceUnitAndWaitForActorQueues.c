#include "types.h"
extern s32 EventScript_PlaceUnitFromCompactCommand(u8 *cmd, s32 a);
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpPlaceUnitAndWaitForActorQueues(u8 *self, u8 *cmd) {
    if (EventScript_PlaceUnitFromCompactCommand(cmd, 1) == 0) {
        return 0x10;
    } else {
        *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
        return 0x15;
    }
}
