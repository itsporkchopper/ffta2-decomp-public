#include "types.h"
typedef struct { u32 descriptor; s16 serial; u8 pad[6]; s8 contextIndex; } S;
extern void MI_CpuFill8(void *, s32, s32);
void EfxCommand_Init(S *command, u32 descriptor, s32 serial, s32 contextIndex) {
    MI_CpuFill8(command, 0, 0x10);
    command->descriptor = descriptor;
    command->serial = serial;
    command->contextIndex = contextIndex;
}
