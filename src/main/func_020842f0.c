#include "types.h"
typedef struct { u8 pad[0xc]; u32 fc; u32 f10; } G;
extern u8 data_0211c9b4[];
extern G data_0212e4b0;
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(void);
extern u32 func_02084244();
extern void func_0201ffa4(u32, u32, u32);
extern void FileEntry_Close(u32);
void func_020842f0(void)
{
    u32 h = FileEntry_Open(data_0211c9b4);
    data_0212e4b0.f10 = FileEntry_GetSize();
    data_0212e4b0.fc = func_02084244();
    func_0201ffa4(h, data_0212e4b0.fc, data_0212e4b0.f10);
    FileEntry_Close(h);
}
