#include "types.h"
extern u32 *func_020a0c74(void);
void SaveData_ClearMenuOptionFlags(void) {
    func_020a0c74();
    *func_020a0c74() &= ~1;
    *func_020a0c74() &= ~2;
    *func_020a0c74() &= ~4;
    *func_020a0c74() &= ~0x10;
}
