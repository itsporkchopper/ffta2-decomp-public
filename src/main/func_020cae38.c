#include "types.h"
typedef struct { u32 v; u32 pad; } P;
extern P data_0213145c[];
extern s32 FileEntry_IsDone(u32 p);
extern void FileEntry_Close(u32 p);
BOOL func_020cae38(void)
{
    u32 p;
    s32 z = 0;
    s32 i = 0;
    goto cond;
body:
    p = data_0213145c[i].v;
    if (p != 0) {
        if (FileEntry_IsDone(p) != 0) {
            FileEntry_Close(p);
            data_0213145c[i].v = z;
        } else {
            return 0;
        }
    }
    i++;
cond:
    if (i < 0x2e) goto body;
    return 1;
}
