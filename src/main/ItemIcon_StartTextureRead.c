#include "types.h"
typedef struct { void *h; } G;
extern G gItemIconTextureReadSlot;
extern u8 *gItemIconBankHeaders[];
extern char gItemIconPakReadOnePathFmt[];
extern s32 ItemIcon_GetBankIndex(u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern void *FileEntry_Open(void *buf);
extern void FileEntry_StartReadRange(void *h, u32 a, u32 off, u32 n);
#pragma opt_propagation off
u32 ItemIcon_StartTextureRead(u32 a, u32 b)
{
    u8 buf[0x40];
    G *g = &gItemIconTextureReadSlot;
    s32 idx;
    s32 t;
    if (g->h != 0) return 0;
    idx = ItemIcon_GetBankIndex(b);
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakReadOnePathFmt, idx);
    g->h = FileEntry_Open(buf);
    goto cond;
body:
    b = (u16)(b - 0x100);
cond:
    if (b >= 0x100) goto body;
    t = (gItemIconBankHeaders[idx] + ((s32)b >> 1))[4];
    if (b & 1) idx = (t >> 4) & 3;
    else idx = t & 3;
    FileEntry_StartReadRange(g->h, a, b << 7, 0x80);
    return idx;
}
