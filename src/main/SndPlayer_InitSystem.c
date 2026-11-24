#include "types.h"

typedef struct {
    u8 pad0[0x98];
    u8 *archiveData;
    u32 archiveCapacity;
    u8 pada0[0x20];
    s32 reservedSlotCount : 4;
    u32 active : 1;
    u32 ownsArchiveData : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[11];
extern s32 gSndSequencePlayerOwners[];
extern u8 *gSndArchiveBuffer;
extern void MI_CpuFill8(void *, u32, u32);
extern void func_0201b1fc(void);
extern u8 *Mem_AllocFromHeap(u32, u32, u32, u32);

void SndPlayer_InitSystem(void)
{
    s32 i;
    u8 *archiveBuffer;
    MI_CpuFill8(gSndPlayers, 0, 0x86c);
    i = 0;
    goto cond;
body:
    gSndSequencePlayerOwners[i] = -1;
    i++;
cond:
    if (i < 0x20) goto body;
    func_0201b1fc();
    archiveBuffer = Mem_AllocFromHeap(1, 0x59800, 1, 1);
    gSndArchiveBuffer = archiveBuffer;
    gSndPlayers[0].archiveData = archiveBuffer;
    gSndPlayers[0].archiveCapacity = 0x7800;
    gSndPlayers[1].archiveData = archiveBuffer + 0x7800;
    gSndPlayers[1].archiveCapacity = 0x34000;
    gSndPlayers[2].archiveData = archiveBuffer + 0x3b800;
    gSndPlayers[2].archiveCapacity = 0x7800;
    gSndPlayers[3].archiveData = archiveBuffer + 0x43000;
    gSndPlayers[3].archiveCapacity = 0x7800;
    gSndPlayers[4].archiveData = archiveBuffer + 0x4a800;
    gSndPlayers[4].archiveCapacity = 0x7800;
    gSndPlayers[5].archiveData = archiveBuffer + 0x52000;
    gSndPlayers[5].archiveCapacity = 0x7800;
    gSndPlayers[6].archiveData = 0;
    gSndPlayers[6].archiveCapacity = 0x41800;
    gSndPlayers[6].f6 = 1;
    gSndPlayers[8].archiveData = 0;
    gSndPlayers[8].archiveCapacity = 0x4b000;
    gSndPlayers[8].f6 = 1;
    gSndPlayers[7].archiveData = archiveBuffer;
    gSndPlayers[7].archiveCapacity = 0x59800;
    gSndPlayers[9].archiveData = archiveBuffer;
    gSndPlayers[9].archiveCapacity = 0x59800;
    gSndPlayers[9].f6 = 1;
    gSndPlayers[10].archiveData = 0;
    gSndPlayers[10].archiveCapacity = 0;
}
