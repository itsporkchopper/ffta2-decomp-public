#include "types.h"
typedef struct N { u32 pad[4]; struct N *f10; } N;
typedef struct { u16 f0; u16 pad; void *f4; N *f8; N *fc; N *f10; N *f14; N *f18; N *f1c; } G;
extern G gUiMenuColorCount;
extern void FileEntry_Close(N *n);
extern u32 Mem_GetAllocationSize(N *p);
void UiResource_FinalizeMenuColorAndIconTableLoads(void)
{
    N *n = gUiMenuColorCount.f8;
    gUiMenuColorCount.f8 = n->f10;
    FileEntry_Close(n);
    gUiMenuColorCount.f0 = Mem_GetAllocationSize(gUiMenuColorCount.f8) >> 1;
    n = gUiMenuColorCount.f14;
    gUiMenuColorCount.f14 = n->f10;
    FileEntry_Close(n);
    n = gUiMenuColorCount.f18;
    gUiMenuColorCount.f18 = n->f10;
    FileEntry_Close(n);
    n = gUiMenuColorCount.f1c;
    gUiMenuColorCount.f1c = n->f10;
    FileEntry_Close(n);
}
