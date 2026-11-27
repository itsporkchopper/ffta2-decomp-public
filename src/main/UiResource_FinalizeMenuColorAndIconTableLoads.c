#include "types.h"
typedef struct N { u32 pad[4]; struct N *f10; } N;
typedef struct { u16 f0; u16 pad; void *f4; N *f8; N *fc; N *f10; N *f14; N *f18; N *f1c; } G;
extern G data_0212f27c;
extern void FileEntry_Close(N *n);
extern u32 Mem_GetAllocationSize(N *p);
void UiResource_FinalizeMenuColorAndIconTableLoads(void)
{
    N *n = data_0212f27c.f8;
    data_0212f27c.f8 = n->f10;
    FileEntry_Close(n);
    data_0212f27c.f0 = Mem_GetAllocationSize(data_0212f27c.f8) >> 1;
    n = data_0212f27c.f14;
    data_0212f27c.f14 = n->f10;
    FileEntry_Close(n);
    n = data_0212f27c.f18;
    data_0212f27c.f18 = n->f10;
    FileEntry_Close(n);
    n = data_0212f27c.f1c;
    data_0212f27c.f1c = n->f10;
    FileEntry_Close(n);
}
