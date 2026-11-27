#include "types.h"
extern s32 EventScript_PlaceUnitFromCompactCommand(u8 *cmd, s32 a);
extern void func_020941b8(void);
s32 EventScript_OpPlaceUnitAndWaitForActorQueues(u8 *self, u8 *cmd) {
    if (EventScript_PlaceUnitFromCompactCommand(cmd, 1) == 0) {
        return 0x10;
    } else {
        *(void **)(self + 0x1c) = (void *)func_020941b8;
        return 0x15;
    }
}
