#include "types.h"
extern void Battle_ReleaseCurrentActionList(void);
s32 EventScript_OpReleaseCurrentActionList(void) {
    Battle_ReleaseCurrentActionList();
    return 0x10;
}
