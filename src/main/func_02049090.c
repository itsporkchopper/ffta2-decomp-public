#include "types.h"
extern u32 func_02049018(u32 a, u32 *b, u32 c);
extern void FileEntry_StartRead(u32 a, u32 b, u32 c);
extern void func_0204905c(u32 a, u32 b);
extern void FileEntry_Close(u32 a);
u32 func_02049090(u32 a, u32 *b, u32 c, u32 (*d)(u32))
{
    u32 h, r;
    h = func_02049018(a, b, c);
    if (h == 0) return 0;
    r = d(*b);
    FileEntry_StartRead(h, r, *b);
    func_0204905c(h, c);
    FileEntry_Close(h);
    return r;
}
