#include "fs_rom_archive.h"

typedef struct {
    u32 cardLockId;
    u32 defaultDmaNo;
    FsOverlayTableRegion arm9OverlayTable;
    FsOverlayTableRegion arm7OverlayTable;
    FsArchive archive;
} FsRomState;

typedef char FsArchiveSize[(sizeof(FsArchive) == 0x5c) ? 1 : -1];
typedef char FsRomStateSize[(sizeof(FsRomState) == 0x74) ? 1 : -1];

// linker-alias: gFsArm9OverlayTableRegion gFsRomState 0x8 .bss
// linker-alias: gFsArm7OverlayTableRegion gFsRomState 0x10 .bss
// linker-alias: gFsRomArchive gFsRomState 0x18 .bss
FsRomState gFsRomState;
char gFsRomArchiveName[] = "rom";

extern s32 CARD_IsPulledOut(u32);
extern void FS_NotifyArchiveAsyncEnd(u32, u32);

void FSi_OnRomReadDone(u32 archive)
{
    u32 result;
    if (CARD_IsPulledOut(archive) != 0) {
        result = 5;
    } else {
        result = 0;
    }
    FS_NotifyArchiveAsyncEnd(archive, result);
}

extern void FSi_OnRomReadDone(u32);
extern void CARDi_ReadRom(u32, u32, u32, u32, u32, u32, u32);

u32 FSi_ReadRomCallback(u32 archive, u32 destination, u32 position, u32 length)
{
    CARDi_ReadRom(gFsRomState.defaultDmaNo, position, destination, length, (u32)FSi_OnRomReadDone, archive, 1);
    return 6;
}

u32 FSi_WriteDummyCallback(void)
{
    return 1;
}

extern void CARD_LockRom(u32);
extern void CARD_UnlockRom(u32);

u32 FSi_RomArchiveProc(u32 file, u32 command)
{
    switch (command) {
    case 9:
        CARD_LockRom((u16)gFsRomState.cardLockId);
        return 0;
    case 10:
        CARD_UnlockRom((u16)gFsRomState.cardLockId);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

u32 FSi_ReadDummyCallback(void)
{
    return 1;
}

u32 FSi_EmptyArchiveProc(void)
{
    return 4;
}

#pragma opt_propagation off

typedef struct {
    u16 mode;
    u8 pad2[0x1fe];
    u32 fntOffset, fntLength, fatOffset, fatLength;
} FsRomSystemInfo;

extern u32 OS_GetLockID(void);
extern void CARD_Init(void);
extern void FS_RegisterArchiveName(void *, void *, u32);
extern void FS_SetArchiveProc(void *, void *, u32);
extern BOOL FS_LoadArchive(void *, u32, u32, u32, u32, u32, void *, void *);

void FSi_InitRom(u32 defaultDmaNo)
{
    FsRomSystemInfo *systemInfo;

    gFsRomState.defaultDmaNo = defaultDmaNo;
    gFsRomState.cardLockId = OS_GetLockID();
    gFsRomState.arm9OverlayTable.tableAddress = 0;
    gFsRomState.arm9OverlayTable.tableSize = 0;
    gFsRomState.arm7OverlayTable.tableAddress = 0;
    gFsRomState.arm7OverlayTable.tableSize = 0;
    CARD_Init();
    FS_InitArchive(&gFsRomArchive);
    FS_RegisterArchiveName(&gFsRomArchive, gFsRomArchiveName, 3);
    systemInfo = (FsRomSystemInfo *)0x027ffc40;
    if (systemInfo->mode == 2) {
        gFsRomState.arm9OverlayTable.tableAddress = (u8 *)-1;
        gFsRomState.arm9OverlayTable.tableSize = 0;
        gFsRomState.arm7OverlayTable.tableAddress = (u8 *)-1;
        gFsRomState.arm7OverlayTable.tableSize = 0;
        FS_SetArchiveProc(&gFsRomArchive, FSi_EmptyArchiveProc, -1);
        FS_LoadArchive(&gFsRomArchive, 0, 0, 0, 0, 0, FSi_ReadDummyCallback, FSi_WriteDummyCallback);
    } else {
        u32 fntOffset, fatOffset;
        FS_SetArchiveProc(&gFsRomArchive, FSi_RomArchiveProc, 0x602);
        fntOffset = systemInfo->fntOffset;
        if (fntOffset != -1 && fntOffset != 0 && (fatOffset = systemInfo->fatOffset) != -1 && fatOffset != 0) {
            FS_LoadArchive(&gFsRomArchive, 0, fatOffset, systemInfo->fatLength, fntOffset, systemInfo->fntLength,
                          FSi_ReadRomCallback, FSi_WriteDummyCallback);
        }
    }
}
