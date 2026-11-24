#include "types.h"
#pragma opt_propagation off

typedef struct {
    u16 mode;
    u8 pad2[0x1fe];
    u32 fntOffset, fntLength, fatOffset, fatLength;
} H;

typedef struct {
    u32 cardLockId, defaultDmaNo, f8, fc, f10, f14;
} G;

extern G data_0212095c;
extern u8 data_02120974[];
extern u8 data_0211b9a0[];
extern u32 OS_GetLockID(void);
extern void func_020103dc(void);
extern void FS_InitArchive(void *);
extern void FS_RegisterArchiveName(void *, void *, u32);
extern void FS_SetArchiveProc(void *, void *, u32);
extern BOOL FS_LoadArchive(void *, u32, u32, u32, u32, u32, void *, void *);
extern void func_0200c654(void);
extern void func_0200c65c(void);
extern void FSi_ReadRomCallback(void);
extern void func_0200c6c8(void);
extern void func_0200c6d0(void);

void FSi_InitRom(u32 defaultDmaNo)
{
    H *systemInfo;

    data_0212095c.defaultDmaNo = defaultDmaNo;
    data_0212095c.cardLockId = OS_GetLockID();
    data_0212095c.f8 = 0;
    data_0212095c.fc = 0;
    data_0212095c.f10 = 0;
    data_0212095c.f14 = 0;
    func_020103dc();
    FS_InitArchive(data_02120974);
    FS_RegisterArchiveName(data_02120974, data_0211b9a0, 3);
    systemInfo = (H *)0x027ffc40;
    if (systemInfo->mode == 2) {
        data_0212095c.f8 = -1;
        data_0212095c.fc = 0;
        data_0212095c.f10 = -1;
        data_0212095c.f14 = 0;
        FS_SetArchiveProc(data_02120974, func_0200c6d0, -1);
        FS_LoadArchive(data_02120974, 0, 0, 0, 0, 0, func_0200c6c8, func_0200c654);
    } else {
        u32 fntOffset, fatOffset;
        FS_SetArchiveProc(data_02120974, func_0200c65c, 0x602);
        fntOffset = systemInfo->fntOffset;
        if (fntOffset != -1 && fntOffset != 0 && (fatOffset = systemInfo->fatOffset) != -1 && fatOffset != 0) {
            FS_LoadArchive(data_02120974, 0, fatOffset, systemInfo->fatLength, fntOffset, systemInfo->fntLength,
                          FSi_ReadRomCallback, func_0200c654);
        }
    }
}
