#include "types.h"
extern u8 *func_020bcb88(void);
s32 EventScript_OpSelectMessageRecord(u8 *self, u8 *cmd) {
    func_020bcb88()[0x12] = cmd[2];
    return 0x10;
}
