#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern void func_0201c010(S *, u32);
extern void func_0201cef0(u32);
extern void func_0201b4c4(void *);

s32 func_02042268(S *s)
{
    if (s->aa0 == 0) {
        return 1;
    }
    if (FileEntry_IsDone(s->aa0) != 1) {
        return 0;
    }
    FileEntry_Close(s->aa0);
    s->aa0 = 0;
    func_0201c010(s, s->a98);
    func_0201cef0(0);
    func_0201b4c4(s->h94);
    return 1;
}
