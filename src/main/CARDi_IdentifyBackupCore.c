#include "types.h"
typedef struct { u32 resultCode; u32 backupType; u8 pad8[0x10]; u32 backupSizeBytes; u32 backupSectorSizeBytes; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u32 f3c; u32 f40; u32 f44; u8 f48; u8 pad49[3]; u32 f4c; } CardBackupIdentificationArgumentPrefixView;
typedef struct { CardBackupIdentificationArgumentPrefixView *ipcArguments; } CardBackupIdentificationStatePrefixView;
extern CardBackupIdentificationStatePrefixView gCardCommonAndThreadStack;
extern void MI_CpuFill8(void *, u32, u32);
void CARDi_IdentifyBackupCore(s32 backupType) {
    CardBackupIdentificationArgumentPrefixView *ipcArguments = gCardCommonAndThreadStack.ipcArguments;
    u32 backupSizeBytes;
    u32 backupTypeCategory;
    MI_CpuFill8(&ipcArguments->backupSizeBytes, 0, 0x48);
    ipcArguments->backupType = backupType;
    ipcArguments->f4c = 0x3f;
    if (backupType == 0) return;
    backupSizeBytes = 1 << ((backupType >> 8) & 0xff);
    backupTypeCategory = backupType & 0xff;
    ipcArguments->backupSizeBytes = backupSizeBytes;
    ipcArguments->f48 = 0xff;
    if (backupTypeCategory == 1) {
        switch (backupSizeBytes) {
        case 0x200:
            ipcArguments->f20 = 0x10;
            ipcArguments->f24 = 1;
            ipcArguments->f28 = 5;
            ipcArguments->f48 = 0xf0;
            break;
        case 0x2000:
            ipcArguments->f20 = 0x20;
            ipcArguments->f24 = 2;
            ipcArguments->f28 = 5;
            ipcArguments->f48 = 0;
            break;
        case 0x10000:
            ipcArguments->f20 = 0x80;
            ipcArguments->f24 = 2;
            ipcArguments->f28 = 10;
            ipcArguments->f48 = 0;
            break;
        default:
            goto fail;
        }
        ipcArguments->backupSectorSizeBytes = ipcArguments->f20;
        ipcArguments->f4c |= 0x340;
        return;
    } else if (backupTypeCategory == 2) {
        switch (backupSizeBytes) {
        case 0x40000:
        case 0x80000:
        case 0x100000:
            ipcArguments->f2c = 0x19;
            ipcArguments->f30 = 300;
            ipcArguments->f44 = 300;
            ipcArguments->f3c = 0x1388;
            ipcArguments->f4c |= 0x480;
            break;
        case 0x200000:
            ipcArguments->f2c = 0x17;
            ipcArguments->f30 = 300;
            ipcArguments->f3c = 500;
            ipcArguments->f40 = 0x1388;
            ipcArguments->f34 = 10000;
            ipcArguments->f38 = 60000;
            ipcArguments->f48 = 0;
            ipcArguments->f4c |= 0x80; ipcArguments->f4c |= 0x400; ipcArguments->f4c |= 0x1000;
            break;
        case 0x400000:
            ipcArguments->f3c = 600;
            ipcArguments->f40 = 3000;
            ipcArguments->f34 = 0x59d8;
            ipcArguments->f38 = 800000;
            ipcArguments->f48 = 0;
            ipcArguments->f4c |= 0x1000;
            break;
        case 0x800000:
            ipcArguments->f3c = 1000;
            ipcArguments->f40 = 3000;
            ipcArguments->f34 = 0x109a0;
            ipcArguments->f38 = 160000;
            ipcArguments->f48 = 0;
            ipcArguments->f4c |= 0x1000;
            break;
        default:
            goto fail;
        }
        ipcArguments->backupSectorSizeBytes = 0x10000;
        ipcArguments->f20 = 0x100;
        ipcArguments->f24 = 3;
        ipcArguments->f28 = 5;
        ipcArguments->f4c |= 0xb40;
        return;
    } else if (backupTypeCategory == 3) {
        if (backupSizeBytes == 0x2000 || backupSizeBytes == 0x8000) {
            ipcArguments->f20 = backupSizeBytes;
            ipcArguments->backupSectorSizeBytes = backupSizeBytes;
            ipcArguments->f24 = 2;
            ipcArguments->f48 = 0;
            ipcArguments->f4c |= 0x340;
            return;
        }
    }
fail:
    ipcArguments->backupSizeBytes = ipcArguments->backupType = 0;
    gCardCommonAndThreadStack.ipcArguments->resultCode = 3;
}
