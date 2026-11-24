#include "types.h"
typedef struct { void *f0; u32 f4; u32 f8; u32 fc; } E;
extern E data_0212f2cc[];
extern void FileEntry_Close(void *p);
extern void Mem_Free(u32 p);
void func_020a5000(u32 idx)
{
    E *e;
    e = &data_0212f2cc[idx];
    if (e->f0 != 0) {
        FileEntry_Close(e->f0);
        e->f0 = 0;
    }
    if (e->fc & 1) {
        if (e->f8 != 0) {
            Mem_Free(e->f8);
            e->f8 = 0;
        }
    } else {
        if (e->f8 != 0) {
            e->f8 = 0;
        }
    }
    e->fc = 0;
    e->f4 = 0;
}
