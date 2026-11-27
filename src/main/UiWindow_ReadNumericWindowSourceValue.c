#include "types.h"
extern u8 *func_020bd270(void);
u32 UiWindow_ReadNumericWindowSourceValue(u8 *o) {
    switch (*(s32 *)(o + 0x84)) {
    case 0: return *(u32 *)(func_020bd270() + 0x25dc);
    case 2: return *(u16 *)(func_020bd270() + 0x25e0);
    default: return *(u32 *)(o + 0x88);
    }
}
