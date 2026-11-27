#include "types.h"

extern s32 EventScript_IsMapViewMoveDone(void);

s32 PartyMenu_IsMapViewMoveDone(void) {
    return EventScript_IsMapViewMoveDone();
}
