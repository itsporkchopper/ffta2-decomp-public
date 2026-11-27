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
extern s32 EfxMapController_GetStatus(void);
extern void Task_Create(u32, void *, u32, u32);
extern void EfxMapController_LoadAndStartSequenceTask(void);
extern u32 EfxMap_StartSequence(u32, u32);

u32 EfxMapController_RequestSequence(u32 cmd)
{
    if (cmd == 0) {
        return 0;
    }
    if (gEfxMapController.b != 0) {
        if (EfxMapController_GetStatus() == 0) {
            Task_Create(4, EfxMapController_LoadAndStartSequenceTask, 0x800, 0xad);
            return 1;
        }
        if (cmd != 10) {
            gEfxMapController.c = cmd;
        }
        return EfxMap_StartSequence(gEfxMapController.b, cmd);
    }
    return 0;
}
