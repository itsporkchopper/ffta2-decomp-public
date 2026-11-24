#include "types.h"
typedef struct N { u8 pad[0x10]; struct N *f10; } N;
typedef struct { N *f[5]; } G;
extern G gEventArchiveIndices;
extern void FileEntry_Close(N *);
void EventScript_FinishArchiveIndexLoads(void)
{
    { N *t = gEventArchiveIndices.f[0]; gEventArchiveIndices.f[0] = t->f10; FileEntry_Close(t); }
    { N *t = gEventArchiveIndices.f[1]; gEventArchiveIndices.f[1] = t->f10; FileEntry_Close(t); }
    { N *t = gEventArchiveIndices.f[2]; gEventArchiveIndices.f[2] = t->f10; FileEntry_Close(t); }
    { N *t = gEventArchiveIndices.f[3]; gEventArchiveIndices.f[3] = t->f10; FileEntry_Close(t); }
    { N *t = gEventArchiveIndices.f[4]; gEventArchiveIndices.f[4] = t->f10; FileEntry_Close(t); }
}
