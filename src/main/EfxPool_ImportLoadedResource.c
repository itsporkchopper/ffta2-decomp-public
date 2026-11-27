#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    u8 path[0x100];
} EfxArchivePathBuffer;

typedef struct {
    u8 typeIndex;
    u8 pad1[3];
    u16 resourceId;
    u8 pad2[0x24c - 6];
} EfxResourceGroupPrototype;

typedef struct Ent {
    u8 b0;
    u8 pad1[0x11];
    u8 name[0x18];
    u8 b2a;
    u8 pad2b;
    u32 w2c;
    u8 pad30[4];
} Ent;

typedef struct Grp {
    u8 b0;
    u8 b1;
    u8 pad2[0xe];
    u8 cnt;
    u8 pad11[3];
    Ent e[1];
} Grp;

typedef struct Lst {
    u8 pad[3];
    u8 cnt;
    u8 pad4[0x10];
    Grp *g[1];
} Lst;

typedef struct Top {
    u8 pad[4];
    u8 pad4[0x28];
    Lst *l[1];
} Top;

typedef struct EfxPoolEntryAccess {
    u32 w0;
    u32 resourceGroup;
    u32 w8;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    u16 resourceId;
    u8 state : 4;
    u8 b16h : 4;
    u8 b17;
    u32 w18;
    u32 w1c;
    u8 sequenceResourceIndex;
    u8 pad21[3];
    u32 w24;
} EfxPoolEntryAccess;

typedef struct { u32 f0; u32 *resources[128]; } EfxSequenceResourceTableAccess;
extern EfxSequenceResourceTableAccess *gEfxCurrentSequenceResourceTable;
extern u8 gEfxAudioArchivePathTemplateStorage[];
extern u8 gEfxAudioCommonArchiveSkipTag[];
extern u8 gEfxAudioEventArchiveSkipTag[];
extern u8 gEfxAudioSumnArchiveSkipTag[];
extern void MI_CpuFill8(void *, u32, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern s32 Efx_ParseResource(u32, u32);
extern u32 Efx_CreateResourceGroup(void *);
extern u32 Efx_GetLoadBuffer(u32);
extern void Efx_ResetLoadRequest(u32);
extern s32 strstr(u8 *, u8 *);
extern void strcat(u8 *, u8 *);
extern void EfxAudio_RetainArchive(u32 *, u8 *, u32);

void EfxPool_ImportLoadedResource(EfxPoolEntryAccess *entry)
{
    u32 i;
    u32 j;
    u32 *sequenceResource;
    u32 *sequenceList;
    u32 k;
    EfxResourceGroupPrototype prototype;
    EfxArchivePathBuffer buf;
    u8 *sequenceGroup;
    u8 *entryData;

    if (entry->w24 == 5) {
        Mem_SetAllocMode(5);
    }
    MI_CpuFill8(&prototype, 0, 0x24c);
    prototype.typeIndex = 1;
    prototype.resourceId = entry->resourceId;
    entry->resourceGroup = Efx_CreateResourceGroup(&prototype);
    if (Efx_ParseResource(Efx_GetLoadBuffer(entry->loadRequestIndex), entry->resourceByteCount) == 0) {
        Efx_ResetLoadRequest(entry->loadRequestIndex);
        if (entry->w24 == 5) {
            Mem_ResetAllocMode();
        }
        entry->state = 4;
        return;
    }
    Efx_ResetLoadRequest(entry->loadRequestIndex);
    i = 0;
    entry->state = 8;
    sequenceResource = gEfxCurrentSequenceResourceTable->resources[entry->sequenceResourceIndex];
    goto ci;
bi:
    sequenceList = (u32 *)sequenceResource[i + 0xb];
    if (sequenceList != 0) {
        j = 0;
        goto cj;
bj:
        sequenceGroup = (u8 *)sequenceList[j + 5];
        if (sequenceGroup != 0 && sequenceGroup[1] == 2) {
            k = 0;
            goto ck;
bk:
            entryData = sequenceGroup + 0x14 + k * 0x34;
            if (entryData[0] == 5 && *(u32 *)(entryData + 0x2c) == 0 && entryData[0x2a] != 0) {
                buf = *(EfxArchivePathBuffer *)gEfxAudioArchivePathTemplateStorage;
                if (strstr(entryData + 0x12, gEfxAudioCommonArchiveSkipTag) == 0
                    && strstr(entryData + 0x12, gEfxAudioEventArchiveSkipTag) == 0
                    && strstr(entryData + 0x12, gEfxAudioSumnArchiveSkipTag) == 0) {
                    strcat(buf.path, entryData + 0x12);
                    EfxAudio_RetainArchive((u32 *)(entryData + 0x2c), buf.path, 0);
                }
            }
            k++;
ck:
            if (k < sequenceGroup[0x10]) goto bk;
        }
        j++;
cj:
        if (j < ((u8 *)sequenceList)[3]) goto bj;
    }
    i++;
ci:
    if (i < 0x10) goto bi;
    if (entry->w24 == 5) {
        Mem_ResetAllocMode();
    }
}
