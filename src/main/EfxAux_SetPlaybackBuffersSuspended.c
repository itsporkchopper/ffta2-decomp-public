#include "types.h"

typedef struct {
    u8 pad[0x40];
    u8 f40_0 : 1;
} Obj2;

extern struct { u32 p0; u32 p4; u32 p8; Obj2 *pc; } data_02127cfc;
extern void EfxAux_RunPlaybackBufferSuspensionTask(void *);
extern void Task_Create(u32, void (*)(void *), u32, u32);
extern void EfxAux_AllocPlaybackBuffers(Obj2 *);

void EfxAux_SetPlaybackBuffersSuspended(s32 flag)
{
    if (data_02127cfc.pc == 0) return;
    if (flag != 0) {
        Task_Create(5, EfxAux_RunPlaybackBufferSuspensionTask, 0x400, 0xad);
        return;
    }
    data_02127cfc.pc->f40_0 = 0;
    if (data_02127cfc.p8 == 0) return;
    EfxAux_AllocPlaybackBuffers(data_02127cfc.pc);
}
