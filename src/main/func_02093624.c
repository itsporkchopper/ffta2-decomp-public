#include "types.h"
typedef struct N { u8 pad[0x10]; struct N *f10; } N;
typedef struct { N *f[5]; } G;
extern G data_0212ef24;
extern void FileEntry_Close(N *);
void func_02093624(void)
{
    { N *t = data_0212ef24.f[0]; data_0212ef24.f[0] = t->f10; FileEntry_Close(t); }
    { N *t = data_0212ef24.f[1]; data_0212ef24.f[1] = t->f10; FileEntry_Close(t); }
    { N *t = data_0212ef24.f[2]; data_0212ef24.f[2] = t->f10; FileEntry_Close(t); }
    { N *t = data_0212ef24.f[3]; data_0212ef24.f[3] = t->f10; FileEntry_Close(t); }
    { N *t = data_0212ef24.f[4]; data_0212ef24.f[4] = t->f10; FileEntry_Close(t); }
}
