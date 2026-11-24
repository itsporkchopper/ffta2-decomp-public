#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(u32 a); } O;
extern const char gMenuSubResPosCopyPathFmt[];
extern u32 func_0201d65c(void);
extern void OS_SPrintf(char *buf, const char *fmt, u32 n);
extern u32 FileEntry_Open(char *name);
extern u32 FileEntry_GetSize(void);
extern u8 *Mem_AllocSigned(u32 a, u32 n);
extern void FileEntry_StartRead(u32 a, u8 *b, u32 c);
extern s32 FileEntry_IsDone(u32 h);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void Mem_FreeThunk(u8 *p);
extern void FileEntry_Close(u32 h);
#pragma opt_propagation off
void func_02102e30(O *o, u32 sel, void *dst)
{
    u32 h4[4];
    char name[0x40];
    u32 h, n;
    u8 *buf;
    u8 *src;
    s32 i;
    u32 off;
    OS_SPrintf(name, gMenuSubResPosCopyPathFmt, func_0201d65c());
    h = FileEntry_Open(name);
    n = FileEntry_GetSize();
    buf = Mem_AllocSigned(5, n);
    FileEntry_StartRead(h, buf, n);
    goto wc;
wb:
    o->f(1);
wc:
    if (FileEntry_IsDone(h) == 0) goto wb;
    i = 0;
    goto cc;
cb:
    h4[i] = ((u32 *)buf)[i];
    i++;
cc:
    if (i < 4) goto cb;
    off = 0x10;
    switch (sel) {
    case 0:
        src = buf + 0x10;
        break;
    case 1:
        src = buf + (off + h4[0]);
        break;
    case 2:
        src = buf + (off + (h4[0] + h4[1]));
        break;
    case 3:
        src = buf + (off + (h4[2] + (h4[0] + h4[1])));
        break;
    }
    MI_CpuCopy8(src, dst, h4[sel]);
    Mem_FreeThunk(buf);
    FileEntry_Close(h);
}
