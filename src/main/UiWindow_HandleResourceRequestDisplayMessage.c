#include "types.h"
extern void UiWindow_ResetRequestState(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern void *ResourceLoad_Start(void *, s32, void *);
extern void UiWindow_InitializeResourceRequestDisplay(void *);
extern void Task_Kill(void *);
extern void UiObj_HideTree(void *);
extern void Text_ReleaseLineList(void *);
extern void Mem_Free(void *);
extern void Heap_FreeById(s32, void *);
extern void ResourceLoad_RequestDestroy(void *);
extern float _fadd(float, float);

typedef struct { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; u32 r : 29; } C8;
typedef struct { u32 lo : 1; s32 f1 : 1; u32 mid : 3; u32 f5 : 1; u32 f6 : 1; s32 f7 : 1; s32 f8 : 1; u32 r : 23; } A8;
#pragma opt_strength_reduction off
typedef struct { u16 a, b; } P;
typedef struct { u8 a, b; u32 c; u8 d, e; u32 f; } L;

typedef struct {
    u8 pad0[0x78]; u32 f78; u32 f7c; u8 f80; u8 pad1[0x22]; u8 fa3; u8 pad2[4];
    A8 a8; s32 ac; s32 b0; u8 b4; u8 pad3[0x13];
    C8 c8; float cc; float d0; float d4; float d8; void *dc; void *e0; void *e4; void *e8;
} O;

s32 UiWindow_HandleResourceRequestDisplayMessage(O *o, u32 *m) {
    switch (m[0]) {
    case 1: {
        u8 *r4 = (u8 *)m[1];
        s32 i;
        UiWindow_ResetRequestState(o);
        o->ac = -1;
        o->b0 = -1;
        MI_CpuFill8((u8 *)o + 0xb4, 0, 0x30);
        o->e4 = 0;
        o->b4 = r4[8];
        i = 0;
        goto c1;
    b1:
        {
            u8 *q = r4 + i * 4;
            u8 *d = (u8 *)o + i * 4;
            i++;
            *(u16 *)(d + 0xb6) = *(u16 *)(q + 0xa);
            *(u16 *)(d + 0xb8) = *(u16 *)(q + 0xc);
        }
    c1:
        if (i < r4[8]) goto b1;
        o->f80 = 0x84;
        o->f7c = *(u32 *)(r4 + 0x1c);
        o->a8.f6 = 1;
        {
            L s;
            s.a = 7;
            s.b = 0xff;
            s.c = *(u32 *)r4;
            s.e = 0xff;
            s.d = 7;
            s.f = *(u32 *)(r4 + 4);
            o->e8 = ResourceLoad_Start(&s, 2, o);
        }
        break;
    }
    case 7:
        o->a8.f8 = 1;
        break;
    case 5:
        o->a8.f5 = 1;
        break;
    case 8:
        if (o->a8.f7) {
            if (o->a8.f8) {
                UiWindow_InitializeResourceRequestDisplay(o);
                o->a8.f7 = 0;
            }
            break;
        }
        if (o->a8.f1) {
            o->c8.f0 = 1;
            o->a8.f1 = 0;
        }
        if (o->cc >= o->d0) {
            if (o->c8.f0 == 0) o->c8.f0 = 1;
        }
        if (o->c8.f0) {
            if (o->e4) {
                Task_Kill(o->e4);
                o->e4 = 0;
            }
            if (o != 0) o->f78 |= 0x80;
            UiObj_HideTree(o);
            o->a8.f5 = 0;
            o->fa3 = 3;
            break;
        }
        if (o->c8.f1) break;
        o->cc = _fadd(o->cc, 0.016666668f);
        if (o->c8.f2) {
            if (o->d8 == -1.0f) o->d8 = o->d0;
            if (o->cc >= o->d8) o->cc = o->d4;
        }
        if (o->cc >= o->d0) o->cc = o->d0;
        break;
    case 6:
        if (o->e0) {
            Text_ReleaseLineList(o->e0);
            o->e0 = 0;
        }
        if (o->dc) {
            Mem_Free(o->dc);
            o->dc = 0;
        }
        if (o->ac != -1) {
            Heap_FreeById(1, &o->ac);
            o->ac = -1;
        }
        if (o->b0 != -1) {
            Heap_FreeById(9, &o->b0);
            o->b0 = -1;
        }
        if (o->e8) {
            ResourceLoad_RequestDestroy(o->e8);
            o->e8 = 0;
        }
        o->a8.f6 = 1;
        o->fa3 = 0x80;
        break;
    case 0: case 2: case 3: case 4:
    default:
        break;
    }
    return 0;
}
