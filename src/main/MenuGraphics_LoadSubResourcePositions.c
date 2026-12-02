#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(u32 a); } TaskYieldPrefixView;
extern const char gMenuSubResPosCopyPathFmt[];
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *buf, const char *fmt, u32 n);
extern u32 FileEntry_Open(char *name);
extern u32 FileEntry_GetSize(u32 entry);
extern u8 *Mem_AllocSigned(u32 heapId, u32 n);
extern void FileEntry_StartRead(u32 entry, u8 *destinationAddress, u32 byteCount);
extern s32 FileEntry_IsDone(u32 entry);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void Mem_FreeThunk(u8 *ptr);
extern void FileEntry_Close(u32 slot);
#pragma opt_propagation off
void MenuGraphics_LoadSubResourcePositions(TaskYieldPrefixView *task, u32 sectionIndex, void *destination)
{
    u32 sectionLengths[4];
    char path[0x40];
    u32 fileHandle, fileSize;
    u8 *fileData;
    u8 *sectionData;
    s32 headerIndex;
    u32 headerSize;
    OS_SPrintf(path, gMenuSubResPosCopyPathFmt, Language_GetResourceCode());
    fileHandle = FileEntry_Open(path);
    fileSize = FileEntry_GetSize(fileHandle);
    fileData = Mem_AllocSigned(5, fileSize);
    FileEntry_StartRead(fileHandle, fileData, fileSize);
    goto wc;
wb:
    task->yieldCallback(1);
wc:
    if (FileEntry_IsDone(fileHandle) == 0) goto wb;
    headerIndex = 0;
    goto cc;
cb:
    sectionLengths[headerIndex] = ((u32 *)fileData)[headerIndex];
    headerIndex++;
cc:
    if (headerIndex < 4) goto cb;
    headerSize = 0x10;
    switch (sectionIndex) {
    case 0:
        sectionData = fileData + 0x10;
        break;
    case 1:
        sectionData = fileData + (headerSize + sectionLengths[0]);
        break;
    case 2:
        sectionData = fileData + (headerSize + (sectionLengths[0] + sectionLengths[1]));
        break;
    case 3:
        sectionData = fileData + (headerSize + (sectionLengths[2] + (sectionLengths[0] + sectionLengths[1])));
        break;
    }
    MI_CpuCopy8(sectionData, destination, sectionLengths[sectionIndex]);
    Mem_FreeThunk(fileData);
    FileEntry_Close(fileHandle);
}
