#include "types.h"

typedef struct { u8 b0; u8 b1; } S;

extern S *func_020894a8(void);
extern s32 Map_IsLoaded(void);
extern s32 EfxMapController_GetStatus(void);

s32 Scene_IsMapAndRequiredEfxReady(void)
{
    if (func_020894a8()->b1 != 0) {
        if (Map_IsLoaded() != 0) {
            if (EfxMapController_GetStatus() == 2) {
                return 1;
            }
        }
        return 0;
    }
    return Map_IsLoaded();
}
