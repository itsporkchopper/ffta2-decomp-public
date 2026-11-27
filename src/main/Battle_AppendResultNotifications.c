#include "types.h"

extern void *Mem_AllocHeap5Tail(u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void *List_Append(void *list, void *node);

typedef struct { u32 flags; u32 w4; u32 w8; u32 wc; u32 pad[7]; } E;
typedef struct { u8 pad[0x10]; union { u32 w; u16 h; } v; u8 pad2[8]; u8 kind; u8 pad3[3]; } N;
typedef struct { u8 pad[0x18]; void *list; } O;

#pragma opt_strength_reduction off
#pragma opt_common_subs off

void Battle_AppendResultNotifications(O *o, u8 *e, s32 n, u32 z, u32 arg)
{
    s32 i;
    s32 off;
    N *nd;

    i = 0;
    goto cond;
body:
    off = i * 0x2c;
    if (*(u32 *)(e + off) & 0x80) {
        nd = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(nd, 0, 0x20);
        nd->v.w = arg;
        if (*(u32 *)(e + off + 0xc) == 0x93) nd->kind = 2;
        else nd->kind = 3;
        o->list = List_Append(o->list, nd);
    }
    if (*(u32 *)(e + off) & 0x40) {
        nd = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(nd, 0, 0x20);
        nd->v.h = *(u32 *)(e + off + 8);
        nd->kind = 0;
        o->list = List_Append(o->list, nd);
    }
    if (*(u32 *)(e + off) & 0x20000) {
        nd = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(nd, 0, 0x20);
        nd->v.h = *(u32 *)(e + off + 8);
        nd->kind = 5;
        o->list = List_Append(o->list, nd);
    }
    if (*(u32 *)(e + off) & 0x10000) {
        nd = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(nd, 0, 0x20);
        nd->v.h = *(u32 *)(e + off + 8);
        nd->kind = 1;
        o->list = List_Append(o->list, nd);
    }
    if (*(u32 *)(e + off) & 0x40000) {
        nd = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(nd, 0, 0x20);
        nd->kind = 4;
        o->list = List_Append(o->list, nd);
    }
    if (*(u32 *)(e + off) & 0x1000000) {
        nd = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(nd, 0, 0x20);
        nd->kind = 6;
        o->list = List_Append(o->list, nd);
    }
    if (*(u32 *)(e + off) & 0x2000000) {
        nd = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(nd, 0, 0x20);
        nd->kind = 7;
        o->list = List_Append(o->list, nd);
    }
    i++;
cond:
    if (i < n) goto body;
}
