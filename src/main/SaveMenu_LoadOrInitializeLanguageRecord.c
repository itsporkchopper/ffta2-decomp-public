#include "types.h"

typedef struct {
    u8 signature[4];
    s8 languageIndex;
} L;

extern s32 SaveMenu_ReadBackupBlocking(void *task, void *backupLockIdAddress, void *buf, s32 five, s32 backupOffset);
extern s32 SaveMenu_WriteBackupBlocking(void *task, void *backupLockIdAddress, void *buf, s32 five, s32 backupOffset);
extern s32 strcmp(void *a, void *b);
extern s32 Language_InitializeResourceIndexFromOwnerInfo(void);
extern void Language_SetResourceIndex(s32 resourceLanguageIndex);
extern u8 gSaveMenuLanguageRecordSignatureStorage[];

s32 SaveMenu_LoadOrInitializeLanguageRecord(void *backupLockIdAddress, s32 backupCapacity)
{
    L languageRecord;
    s32 savedLanguageIndex;
    s32 r;
    r = SaveMenu_ReadBackupBlocking(0, backupLockIdAddress, languageRecord.signature, 5, backupCapacity - 5);
    if (r == 0) {
        savedLanguageIndex = languageRecord.languageIndex;
        languageRecord.languageIndex = 0;
        if (strcmp(gSaveMenuLanguageRecordSignatureStorage, languageRecord.signature) == 0 && savedLanguageIndex >= 0 && savedLanguageIndex <= 3 && savedLanguageIndex != 1) {
            Language_SetResourceIndex(savedLanguageIndex);
        } else {
            languageRecord.languageIndex = Language_InitializeResourceIndexFromOwnerInfo();
            languageRecord.signature[0] = 0x4c;
            languageRecord.signature[1] = 0x41;
            languageRecord.signature[2] = 0x4e;
            languageRecord.signature[3] = 0x47;
            r = SaveMenu_WriteBackupBlocking(0, backupLockIdAddress, languageRecord.signature, 5, backupCapacity - 5);
        }
    }
    return r;
}
