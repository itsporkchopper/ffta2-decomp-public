#include "types.h"
extern void func_02048fec(u32 a);
extern u32 FileEntry_Open(u32 a);
extern u32 FileEntry_GetSize(u32 a);
extern void FileEntry_Close(u32 a);
u32 func_02049018(u32 a, u32 *out, u32 c)
{
    u32 r;
    func_02048fec(c);
    r = FileEntry_Open(a);
    *out = FileEntry_GetSize(r);
    if (*out == 0) {
        FileEntry_Close(r);
        r = 0;
    }
    return r;
}
