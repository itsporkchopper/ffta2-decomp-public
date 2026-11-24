#include "types.h"

extern u8 data_0211be84[];
extern u8 data_0211bea0[];
extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } data_02127cfc;
extern void *FileEntry_Open(void *);
extern u32 FileEntry_GetSize(void *);
extern void *Mem_AllocByCategory(u32, u32);
extern void FileEntry_ReadBlocking(void *, void *, u32);
extern void FileEntry_Close(void *);
extern u32 func_02022060(void *, u32);
extern void Mem_FreeAny(void *);

void func_02021f40(void)
{
    void *h, *b;
    u32 sz;
    h = FileEntry_Open(data_0211be84);
    sz = FileEntry_GetSize(h);
    b = Mem_AllocByCategory(sz, 2);
    FileEntry_ReadBlocking(h, b, sz);
    FileEntry_Close(h);
    data_02127cfc.pc = func_02022060(b, 1);
    Mem_FreeAny(b);
    h = FileEntry_Open(data_0211bea0);
    sz = FileEntry_GetSize(h);
    b = Mem_AllocByCategory(sz, 2);
    FileEntry_ReadBlocking(h, b, sz);
    FileEntry_Close(h);
    data_02127cfc.p4 = func_02022060(b, 0);
    Mem_FreeAny(b);
}
