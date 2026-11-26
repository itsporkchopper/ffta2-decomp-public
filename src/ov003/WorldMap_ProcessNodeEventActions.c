#include "types.h"

typedef struct E { u8 pad[0x14]; s32 kind; u8 pad2[0x30 - 0x18]; } E;
typedef struct G { u8 pad0[0x8360]; E *p8360; } G;
extern G *gWorldMap;
extern s32 func_02091f4c(u32 a);
extern void WorldMap_PlaySound(u32 a);
extern u32 WorldMap_ProcessPendingActions(u32 *a, u32 b, s32 c);
extern void WorldMap_SetMenuButtonVisible(u32 a);
extern void WorldMap_UpdateNodeStateEffects(u32 a);
extern s32 WorldMap_AreNodeRemovalTransitionsIdle(void);

u32 WorldMap_ProcessNodeEventActions(u32 *a, s32 b, s32 c)
{
    s32 t;
    u32 r;
    t = func_02091f4c(8);
    if (t != 0 && c != 0) WorldMap_PlaySound(1);
    r = WorldMap_ProcessPendingActions(a, 0xc, t);
    if ((r & 1) != 0) {
        switch (gWorldMap->p8360[b].kind) {
        case 5: case 6: case 8: case 0x11: case 0x12: case 0x13: case 0x14:
            WorldMap_SetMenuButtonVisible(0);
            break;
        }
        WorldMap_UpdateNodeStateEffects(0);
        if (WorldMap_AreNodeRemovalTransitionsIdle() == 0) {
            WorldMap_SetMenuButtonVisible(0);
            for (;;) {
                if (WorldMap_AreNodeRemovalTransitionsIdle() != 0) {
                    switch (gWorldMap->p8360[b].kind) {
                    case 5: case 6: case 8: case 0x11: case 0x12: case 0x13: case 0x14:
                        break;
                    default:
                        WorldMap_SetMenuButtonVisible(1);
                        break;
                    }
                    break;
                }
                WorldMap_UpdateNodeStateEffects(0);
                ((void (*)(u32))a[3])(1);
            }
        }
    }
    return r;
}
