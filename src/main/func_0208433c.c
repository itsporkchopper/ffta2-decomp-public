#include "types.h"
typedef struct { u8 pad0[2]; u16 f2; u8 pad[4]; u32 f8; u8 pad2[0x10]; u16 *f1c; } G;
extern u8 data_0211c9d0[];
extern G data_0212e4b0;
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(void);
extern u16 *func_02084244();
extern void func_0201ffa4(u32, u16 *, u32);
extern void FileEntry_Close(u32);
void func_0208433c(void)
{
    u32 h = FileEntry_Open(data_0211c9d0);
    data_0212e4b0.f8 = FileEntry_GetSize();
    data_0212e4b0.f1c = func_02084244();
    func_0201ffa4(h, data_0212e4b0.f1c, data_0212e4b0.f8);
    data_0212e4b0.f2 = *data_0212e4b0.f1c;
    FileEntry_Close(h);
}
