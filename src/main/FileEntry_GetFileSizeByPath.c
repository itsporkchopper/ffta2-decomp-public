#include "types.h"

typedef struct {
    u8 pad[0x24];
    s32 a;
    s32 b;
} S;
extern S data_021261e4;
extern void FS_OpenFile(S *s, u32 v);
extern void FS_CloseFile(S *s);

s32 FileEntry_GetFileSizeByPath(u32 v)
{
    s32 d;
    FS_OpenFile(&data_021261e4, v);
    d = data_021261e4.b - data_021261e4.a;
    FS_CloseFile(&data_021261e4);
    return d;
}
