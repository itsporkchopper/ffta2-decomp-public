#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

extern G gEfxMapController;
extern u32 EfxMapController_RequestSequence(u32);
extern void EfxMap_RequestReleaseThunk(u32);

void EfxMapController_InterruptOrRestoreSequence(u32 a, u32 b)
{
    gEfxMapController.d = a;
    if (a != 0) {
        if (b != 0) {
            EfxMapController_RequestSequence(10);
        } else {
            EfxMap_RequestReleaseThunk(gEfxMapController.b);
        }
    } else {
        EfxMapController_RequestSequence(gEfxMapController.c);
    }
}
