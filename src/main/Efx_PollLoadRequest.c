#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298e8[];
extern s32 FileEntry_IsDone(u32 a);
extern void FileEntry_Close(u32 a);
s32 Efx_PollLoadRequest(u32 i)
{
    s32 r = FileEntry_IsDone(data_021298e8[i].a);
    if (r != 0) {
        FileEntry_Close(data_021298e8[i].a);
        data_021298e8[i].a = 0;
    }
    return r;
}
