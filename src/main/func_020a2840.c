#include "types.h"
extern void func_02088864(void);
extern void func_020887f8(void);
extern u32 Scene_FinishSharedWindowTextureRebinding(void);
u32 func_020a2840(u32 k) {
    switch (k) {
    case 0:
        func_02088864();
        break;
    case 1:
        func_020887f8();
        if (Scene_FinishSharedWindowTextureRebinding() == 0) {
            return 0;
        }
        break;
    }
    return 1;
}
