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

extern S *func_02042058(u32);
extern s32 FileEntry_GetSize(u32);
extern u32 Mem_AllocFromHeap(u32, u32, u32, u32);
extern void FileEntry_StartRead(u32, u32, s32);
extern void func_0201b4c4(void *);

#pragma opt_strength_reduction off
S *func_02042080(u32 a, u32 idx)
{
    S *s;
    s32 r;
    s32 j;
    s = func_02042058(idx);
    s->aa4 = idx;
    s->aa0 = a;
    r = FileEntry_GetSize(a);
    switch (idx) {
    case 0:
    case 1:
    case 6:
    case 8:
        s->n = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        s->n = (r + 0x77ff) / 0x7800;
        break;
    case 7:
    case 9:
        s->n = 1;
        break;
    }
    s->f5 = 0;
    if (idx == 6) {
        s->a98 = Mem_AllocFromHeap(5, 0x41800, 1, 0);
        s->f5 = 1;
    }
    if (idx == 8) {
        s->a98 = Mem_AllocFromHeap(5, 0x4b000, 1, 0);
        s->f5 = 1;
    }
    FileEntry_StartRead(s->aa0, s->a98, r);
    func_0201b4c4(s->h94);
    j = 0;
    goto cond;
body:
    (s + j)->f4 = 1;
    j++;
cond:
    if (j < s->n) goto body;
    return s;
}
