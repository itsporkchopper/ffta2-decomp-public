#include "efx_sequence_state.h"

extern void MI_CpuFill8(void *, s32, s32);

void EfxCommand_Init(EfxCommandContext *command, EfxCommandResource *resource, s32 serial, s32 contextIndex)
{
    MI_CpuFill8(command, 0, sizeof(*command));
    command->resource = resource;
    command->serial = serial;
    command->attachmentContextIndex = contextIndex;
}
