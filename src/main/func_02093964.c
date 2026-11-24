#include "types.h"
typedef struct { s32 f[8]; } G;
typedef struct { s32 f[5]; } H;
extern H data_0212ef24;
extern G data_0212ef38;
extern u8 gEventAllPakPath[], gBtScrAllPakPath[];
extern void func_020938d0(void);
extern s32 FileEntry_OpenPacked();
extern s32 FileEntry_GetSize();
extern s32 Mem_AllocFromHeap();
extern void FileEntry_ReadBlocking();
extern void FileEntry_Close();
extern void func_02093738();
s32 func_02093964(s32 a, s32 b)
{
    s32 n;
    s32 h;
    s32 p;
    func_020938d0();
    h = FileEntry_OpenPacked(data_0212ef24.f[0], gEventAllPakPath, a, 1);
    n = FileEntry_GetSize();
    if (n == 4) {
        FileEntry_Close(h);
        return 0;
    }
    p = Mem_AllocFromHeap(2, n >= 0 ? n : -n, 2, 0);
    FileEntry_ReadBlocking(h, p, n);
    FileEntry_Close(h);
    data_0212ef38.f[0] = p;
    if (b != 0) {
        h = FileEntry_OpenPacked(data_0212ef24.f[2], gBtScrAllPakPath, b, 1);
        n = FileEntry_GetSize();
        if (n <= 0) {
            FileEntry_Close(h);
            goto end;
        }
        p = Mem_AllocFromHeap(2, n >= 0 ? n : -n, 2, 0);
        FileEntry_ReadBlocking(h, p, n);
        FileEntry_Close(h);
        data_0212ef38.f[2] = p;
    }
end:
    func_02093738(a);
    return 1;
}
