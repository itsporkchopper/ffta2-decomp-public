#include "types.h"
extern const char data_0211c2b8[], data_0211c2d0[], data_0211c2f4[], data_0211c318[];
extern void OS_SPrintf(char *d, const char *f, u32 a);
extern u32 func_0201d65c(void);
extern u32 FileEntry_Open(const char *s);
extern void FileEntry_ReadBlocking(u32 a, u32 b, u32 c);
extern void FileEntry_Close(u32 a);
void Efx_ReadCommonResource(u32 k, u32 x, u32 b, u32 c)
{
    char buf[64];
    u32 r;
    switch (k) {
    case 0:
        r = FileEntry_Open(data_0211c2b8);
        break;
    case 4:
        OS_SPrintf(buf, data_0211c2d0, func_0201d65c());
        r = FileEntry_Open(buf);
        break;
    case 6:
        OS_SPrintf(buf, data_0211c2f4, func_0201d65c());
        r = FileEntry_Open(buf);
        break;
    case 8:
        break;
    case 7:
        r = FileEntry_Open(data_0211c318);
        break;
    }
    FileEntry_ReadBlocking(r, c, b);
    FileEntry_Close(r);
}
