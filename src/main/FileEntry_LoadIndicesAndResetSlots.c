#pragma opt_strength_reduction off
#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern u8 gFileEntryBackupActivityMarkerAnchor;
extern const u8 gFileEntryPcIndexSizePath[];
extern const u8 gFileEntryPcIndexReadPath[];
extern const u8 gFileEntryEffectTableSizePath[];
extern const u8 gFileEntryEffectTableReadPath[];
extern const u8 gFileEntryPcArchiveOpenPath[];
extern E *gFileEntryPackedPathIndexBuffer;
extern E *gFileEntryEffectTableBuffer;
extern struct {
    u32 pad;
    u32 f4;
} gFileEntryReadThreadStateAndPathHashSize;
extern u8 gFileEntryArchiveFile[];
extern u8 gFileEntries[];
extern u8 gFileEntryQueue[];
extern u32 gFileEntryReadThreadEnabled;

extern s32 FileEntry_GetFileSizeByPath(const u8 *p);
extern E *Mem_AllocFromHeap(u32 a, s32 b, u32 c, s32 d);
extern void FileEntry_ReadFileBlocking(const u8 *p, E *e, s32 n);
extern void FS_OpenFile(u8 *p, const u8 *q);

void FileEntry_LoadIndicesAndResetSlots(void)
{
    s32 n;
    s32 i;
    s32 f;
    s32 m;
    gFileEntryBackupActivityMarkerAnchor = 0;
    n = FileEntry_GetFileSizeByPath(gFileEntryPcIndexSizePath);
    m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    gFileEntryPackedPathIndexBuffer = Mem_AllocFromHeap(0, m, 1, f);
    FileEntry_ReadFileBlocking(gFileEntryPcIndexReadPath, gFileEntryPackedPathIndexBuffer, n);
    n = FileEntry_GetFileSizeByPath(gFileEntryEffectTableSizePath);
    m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    gFileEntryEffectTableBuffer = Mem_AllocFromHeap(0, m, 1, f);
    FileEntry_ReadFileBlocking(gFileEntryEffectTableReadPath, gFileEntryEffectTableBuffer, n);
    gFileEntryReadThreadStateAndPathHashSize.f4 = gFileEntryPackedPathIndexBuffer->a;
    FS_OpenFile(gFileEntryArchiveFile, gFileEntryPcArchiveOpenPath);
    i = 0;
    goto c1;
b1:
    gFileEntries[i * 0x20] = 0;
    i++;
c1:
    if (i < 0x60) goto b1;
    i = 0;
    goto c2;
b2:
    gFileEntryQueue[i] = 0xff;
    i++;
c2:
    if (i < 0x60) goto b2;
    gFileEntryReadThreadEnabled = 0;
}
