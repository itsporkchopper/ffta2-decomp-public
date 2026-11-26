#include "types.h"
typedef struct { u8 pad[0x9c]; u8 f : 1; } Q;
extern Q *func_020e89a0(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 func_020ef450(void);
extern void WorldMap_SetMenuButtonVisible(u32 a);
u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void)
{
    u32 r4;
    if (!func_020e89a0()->f) {
        r4 = SaveData_GetByteVariable(0xc3);
        if (r4 == func_020ef450()) {
            WorldMap_SetMenuButtonVisible(0);
            return 1;
        }
    } else {
        r4 = SaveData_GetByteVariable(0xc3);
        if (r4 != func_020ef450()) {
            WorldMap_SetMenuButtonVisible(0);
            return 1;
        }
    }
    return 0;
}
