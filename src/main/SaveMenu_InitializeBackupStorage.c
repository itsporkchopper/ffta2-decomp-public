#include "types.h"

typedef struct {
    u16 h;
    u16 pad;
    u8 buf[0x1b8];
} S;

extern s32 Language_InitializeResourceIndexFromOwnerInfo(void);
extern void SaveMenu_SetRememberedSlotIndex(s32 v);
extern void SaveMenu_ClearBackupInitializationStoragePrefix(void);
extern s32 SaveMenu_ProbeBackupCapacity(void *h);
extern s32 SaveMenu_ReadDirectoryBlocks(s32 a, void *b, void *c);
extern s32 SaveMenu_HasInvalidDirectoryMarkers(void *b);
extern void SaveMenu_InitializeEmptyDirectoryBlocks(void *b);
extern s32 SaveMenu_WriteBackupBlocking(s32 o, void *h, void *buf, s32 n, s32 c);
extern s32 SaveMenu_LoadOrInitializeLanguageRecord(void *h, s32 n);
extern void OS_ReleaseLockID(u32 h);

s32 SaveMenu_InitializeBackupStorage(void)
{
    S s;
    s32 r4;
    s32 r5;
    s32 r6 = 0;
    Language_InitializeResourceIndexFromOwnerInfo();
    SaveMenu_SetRememberedSlotIndex(-1);
    SaveMenu_ClearBackupInitializationStoragePrefix();
    r5 = SaveMenu_ProbeBackupCapacity(&s.h);
    if (r5 < 0) return 1;
    r4 = SaveMenu_ReadDirectoryBlocks(r6, s.buf, &s.h);
    if (r4 == 0) {
        if (SaveMenu_HasInvalidDirectoryMarkers(s.buf) == 1) {
            SaveMenu_InitializeEmptyDirectoryBlocks(s.buf);
            r4 = SaveMenu_WriteBackupBlocking(r6, &s.h, s.buf, 0x1b8, r6);
            r6 = 1;
        }
        if (r4 == 0) r4 = SaveMenu_LoadOrInitializeLanguageRecord(&s.h, r5);
    }
    OS_ReleaseLockID(s.h);
    s.h = 0;
    if (r4 != 1) return 0;
    if (r6 == 1) return 0x400;
    return 1;
}
