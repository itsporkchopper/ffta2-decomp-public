#include "types.h"

typedef struct { u8 b0; u8 b1; } S;

extern S *func_020894a8(void);
extern void Map_RequestUnload(void);
extern void EfxMapController_ReleaseResources(void);
extern void EventScript_FreeStateBuffer(void);

void func_02088b30(void)
{
    S *s = func_020894a8();
    Map_RequestUnload();
    if (s->b1 == 0) {
        return;
    }
    EfxMapController_ReleaseResources();
    EventScript_FreeStateBuffer();
}
