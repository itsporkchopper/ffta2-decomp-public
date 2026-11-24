#include "types.h"
typedef struct { void *f0; u32 f4; u32 f8; u32 fc; } E;
extern E gItemIconLoadSlots[];
extern u32 gItemIconBankHeaders[];
extern char gItemIconPakReadPathFmt[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern void *FileEntry_Open(void *buf);
extern u32 FileEntry_GetSize(void);
extern void FileEntry_StartRead(void *a, u32 b, u32 c);
void ItemIcon_StartBankRead(u32 idx, u32 b)
{
    u8 buf[0x40];
    E *e = &gItemIconLoadSlots[idx];
    if (e->f0 != 0 || e->f8 != 0) return;
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakReadPathFmt, idx);
    e->f0 = FileEntry_Open(buf);
    FileEntry_StartRead(e->f0, b, FileEntry_GetSize());
    e->f8 = b;
    e->f4 = gItemIconBankHeaders[idx];
    e->fc = 0;
}
