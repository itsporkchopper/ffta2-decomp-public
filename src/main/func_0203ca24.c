#include "types.h"
typedef struct { u32 a; void *b; } R;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } S;
extern s32 FileEntry_IsDone(u32 h);
extern void FileEntry_Close(u32 h);
extern void func_0203c9f0(void *p, void *q);
extern void Mem_Free(void *p);
void func_0203ca24(void *p, R *r, S *s)
{
w:  if (FileEntry_IsDone(r->a) == 0) {
        s->f0c(1);
        goto w;
    }
    FileEntry_Close(r->a);
    func_0203c9f0(p, r->b);
    Mem_Free(r->b);
}
