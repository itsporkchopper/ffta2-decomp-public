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

extern S gSndPlayers[];

extern u32 FileEntry_OpenPacked(u32, u32, u32, u32);
extern s32 FileEntry_GetSize(u32);
extern void FileEntry_Close(u32);
extern S *func_02042080(u32, u32);

S *func_0204222c(u32 a, u32 b, u32 c, u32 d)
{
    u32 r = FileEntry_OpenPacked(a, b, c, 1);
    if (FileEntry_GetSize(r) == 0) {
        FileEntry_Close(r);
        return 0;
    }
    return func_02042080(r, d);
}
