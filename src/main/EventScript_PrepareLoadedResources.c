#include "types.h"
typedef struct { s32 f[8]; } G;
typedef struct { s32 f[5]; } H;
extern G gEventResources;
extern H gEventArchiveIndices;
extern u8 gEventMessagePakPathFmt[];
extern s32 Language_GetResourceIndex();
extern void OS_SPrintf();
extern s32 FileEntry_OpenPacked();
extern s32 FileEntry_GetSize();
extern s32 Mem_AllocFromHeap();
extern void FileEntry_ReadBlocking();
extern void FileEntry_Close();
extern s32 ScriptVm_GetContextSizeForProgram();
extern void MI_CpuFill8();
extern void ScriptVm_BindProgram();
extern void EventScript_DispatchVmNative();
#pragma opt_lifetimes off
void EventScript_PrepareLoadedResources(s32 a)
{
    u8 buf[0x20];
    s32 *base;
    s32 n;
    s32 h;
    s32 p;
    s32 q;
    s32 fl;
    s32 m;
    base = (s32 *)gEventResources.f[0];
    if ((s32)base == -1) return;
    gEventResources.f[5] = (s32)base + base[0];
    gEventResources.f[6] = (s32)base + base[1];
    n = gEventArchiveIndices.f[1];
    gEventResources.f[3] = (s32)base + base[2];
    gEventResources.f[4] = (s32)base + base[3];
    OS_SPrintf(buf, gEventMessagePakPathFmt, Language_GetResourceIndex());
    h = FileEntry_OpenPacked(n, buf, a, 1);
    n = FileEntry_GetSize();
    if (n > 0) {
        p = Mem_AllocFromHeap(2, n >= 0 ? n : -n, 2, 0);
        FileEntry_ReadBlocking(h, p, n);
    }
    FileEntry_Close(h);
    if (n > 0) {
        gEventResources.f[1] = p;
        gEventResources.f[5] = p;
    } else {
        gEventResources.f[1] = -1;
        gEventResources.f[5] = -1;
    }
    if (gEventResources.f[6] == gEventResources.f[3]) gEventResources.f[6] = -1;
    q = gEventResources.f[2];
    if (q == -1) return;
    n = ScriptVm_GetContextSizeForProgram(q, 0x200);
    m = n;
    fl = n < 0 ? 0 : (m = n, 1);
    p = Mem_AllocFromHeap(2, m >= 0 ? m : -m, 2, fl);
    MI_CpuFill8(p, 0, m);
    ScriptVm_BindProgram(p, q, 0x200, EventScript_DispatchVmNative);
    gEventResources.f[7] = p;
}
