#include "types.h"
typedef struct {
    u8 pad[0x3ddc];
    u32 (*f3ddc)(void);
} C;
extern u8 gNaUnitAnimTablePath[];
extern u32 FileEntry_Open(void *p);
extern u32 FileEntry_GetSize(u32 h);
extern void FileEntry_StartRead(u32 a, u32 b, u32 c);
void func_0203c9ac(C *p, u32 *out)
{
    u32 r;
    out[0] = FileEntry_Open(gNaUnitAnimTablePath);
    r = FileEntry_GetSize(out[0]);
    out[1] = p->f3ddc();
    FileEntry_StartRead(out[0], out[1], r);
}
