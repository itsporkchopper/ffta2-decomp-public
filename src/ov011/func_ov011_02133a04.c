#include "types.h"

extern s32 func_ov011_021408f8(void *);
extern s32 Obj_IsCurrentById(void *);
extern void Obj_SetCurrentById(void *);

s32 func_ov011_02133a04(u8 *self) {
    if (func_ov011_021408f8(*(void **)(self + 0x7c)) != 0) {
        if (Obj_IsCurrentById(*(void **)(self + 0x80)) == 0) {
            Obj_SetCurrentById(*(void **)(self + 0x80));
            return 1;
        }
    }
    return 4;
}
