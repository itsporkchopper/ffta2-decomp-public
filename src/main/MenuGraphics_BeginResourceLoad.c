#include "types.h"
typedef struct { u32 a, b; } H;
extern const char data_0211e71c[];
typedef struct { u32 f0, f4, f8, fc; } G;
extern G data_02131cf0;
extern u32 func_0201d65c(void);
extern void OS_SPrintf(char *buf, const char *fmt, u32 n);
extern u32 func_0201fce4(u32 a, char *buf, u32 b, u32 c);
extern u32 FileEntry_GetSize(void);
extern void FileEntry_Close(u32 h);
extern u32 Mem_AllocByCategory(u32 a, u32 b);
extern void FileEntry_StartRead(u32 a, u32 b, u32 c);
s32 MenuGraphics_BeginResourceLoad(H *h, u32 b, u32 c)
{
    char buf[0x40];
    u32 r;
    OS_SPrintf(buf, data_0211e71c, func_0201d65c());
    h->a = func_0201fce4(data_02131cf0.f0, buf, b, 1);
    r = FileEntry_GetSize();
    if (r == 0) {
        FileEntry_Close(h->a);
        h->a = 0;
        return 0;
    }
    h->b = Mem_AllocByCategory(r, c);
    FileEntry_StartRead(h->a, h->b, r);
    return 1;
}
