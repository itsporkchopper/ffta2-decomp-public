#include "types.h"
typedef struct { s32 f[8]; } G;
typedef struct { s32 f[5]; } H;
extern G data_0212ef38;
extern H data_0212ef24;
extern u8 gEventMessagePakPathFmt[];
extern s32 func_0201d63c();
extern void OS_SPrintf();
extern s32 FileEntry_OpenPacked();
extern s32 FileEntry_GetSize();
extern s32 Mem_AllocFromHeap();
extern void FileEntry_ReadBlocking();
extern void FileEntry_Close();
extern s32 ScriptVm_GetContextSizeForProgram();
extern void MI_CpuFill8();
extern void ScriptVm_BindProgram();
extern void func_02100e34();
#pragma opt_lifetimes off
void func_02093738(s32 a)
{
    u8 buf[0x20];
    s32 *base;
    s32 n;
    s32 h;
    s32 p;
    s32 q;
    s32 fl;
    s32 m;
    base = (s32 *)data_0212ef38.f[0];
    if ((s32)base == -1) return;
    data_0212ef38.f[5] = (s32)base + base[0];
    data_0212ef38.f[6] = (s32)base + base[1];
    n = data_0212ef24.f[1];
    data_0212ef38.f[3] = (s32)base + base[2];
    data_0212ef38.f[4] = (s32)base + base[3];
    OS_SPrintf(buf, gEventMessagePakPathFmt, func_0201d63c());
    h = FileEntry_OpenPacked(n, buf, a, 1);
    n = FileEntry_GetSize();
    if (n > 0) {
        p = Mem_AllocFromHeap(2, n >= 0 ? n : -n, 2, 0);
        FileEntry_ReadBlocking(h, p, n);
    }
    FileEntry_Close(h);
    if (n > 0) {
        data_0212ef38.f[1] = p;
        data_0212ef38.f[5] = p;
    } else {
        data_0212ef38.f[1] = -1;
        data_0212ef38.f[5] = -1;
    }
    if (data_0212ef38.f[6] == data_0212ef38.f[3]) data_0212ef38.f[6] = -1;
    q = data_0212ef38.f[2];
    if (q == -1) return;
    n = ScriptVm_GetContextSizeForProgram(q, 0x200);
    m = n;
    fl = n < 0 ? 0 : (m = n, 1);
    p = Mem_AllocFromHeap(2, m >= 0 ? m : -m, 2, fl);
    MI_CpuFill8(p, 0, m);
    ScriptVm_BindProgram(p, q, 0x200, func_02100e34);
    data_0212ef38.f[7] = p;
}
