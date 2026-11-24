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

extern G gFsRomState;
extern u8 gFsRomArchive[];
extern u8 gFsRomArchiveName[];
extern u32 OS_GetLockID(void);
extern void CARD_Init(void);
extern void FS_InitArchive(void *);
extern void FS_RegisterArchiveName(void *, void *, u32);
extern void FS_SetArchiveProc(void *, void *, u32);
extern BOOL FS_LoadArchive(void *, u32, u32, u32, u32, u32, void *, void *);
extern void FSi_WriteDummyCallback(void);
extern void FSi_RomArchiveProc(void);
extern void FSi_ReadRomCallback(void);
extern void FSi_ReadDummyCallback(void);
extern void FSi_EmptyArchiveProc(void);

void FSi_InitRom(u32 defaultDmaNo)
{
    H *systemInfo;

    gFsRomState.defaultDmaNo = defaultDmaNo;
    gFsRomState.cardLockId = OS_GetLockID();
    gFsRomState.f8 = 0;
    gFsRomState.fc = 0;
    gFsRomState.f10 = 0;
    gFsRomState.f14 = 0;
    CARD_Init();
    FS_InitArchive(gFsRomArchive);
    FS_RegisterArchiveName(gFsRomArchive, gFsRomArchiveName, 3);
    systemInfo = (H *)0x027ffc40;
    if (systemInfo->mode == 2) {
        gFsRomState.f8 = -1;
        gFsRomState.fc = 0;
        gFsRomState.f10 = -1;
        gFsRomState.f14 = 0;
        FS_SetArchiveProc(gFsRomArchive, FSi_EmptyArchiveProc, -1);
        FS_LoadArchive(gFsRomArchive, 0, 0, 0, 0, 0, FSi_ReadDummyCallback, FSi_WriteDummyCallback);
    } else {
        u32 fntOffset, fatOffset;
        FS_SetArchiveProc(gFsRomArchive, FSi_RomArchiveProc, 0x602);
        fntOffset = systemInfo->fntOffset;
        if (fntOffset != -1 && fntOffset != 0 && (fatOffset = systemInfo->fatOffset) != -1 && fatOffset != 0) {
            FS_LoadArchive(gFsRomArchive, 0, fatOffset, systemInfo->fatLength, fntOffset, systemInfo->fntLength,
                          FSi_ReadRomCallback, FSi_WriteDummyCallback);
        }
    }
}
