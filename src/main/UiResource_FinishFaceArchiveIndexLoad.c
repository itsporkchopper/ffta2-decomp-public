#include "types.h"
typedef struct N { u32 pad[4]; struct N *f10; } N;
typedef struct { u32 pad[3]; N *f; } G;
extern G data_0212f27c;
extern void FileEntry_Close(void *p);
void UiResource_FinishFaceArchiveIndexLoad(void)
{
    G *g = &data_0212f27c;
    N *n = g->f;
    g->f = n->f10;
    FileEntry_Close(n);
}
