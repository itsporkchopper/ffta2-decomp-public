#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;
typedef struct {
    N *head;
    N *tail;
    u16 h8;
} G;
typedef struct {
    s16 a;
    s8 b;
    s8 c;
} K;

extern G *data_02128f1c;
extern void MI_CpuCopy8(void *, void *, u32);
extern N *func_02036af4(K *);
extern u32 Efx_ReadResourcePayloadByKind(N *, u32);
extern N *Mem_AllocByCategory(u32, u32);
extern void func_02034c9c(N *, K *);
extern u32 func_02034e48(N *, u32);
extern void func_02036cb0(N *, K *);
extern u32 Efx_ReadTextureResourcePayload(N *, u32);
extern void func_02033e38(N *, K *);
extern u32 Efx_ReadSpriteResourcePayload(N *, u32);
extern void func_02037248(N *, K *);
extern u32 func_020372e4(N *, u32);
extern void func_02040bc8(N *, K *);
extern u32 Color_ReadTransferResourcePayload(N *, u32);
extern void func_02041a18(N *, K *);
extern u32 Efx_ReadOamSpriteResourcePayload(N *, u32);
extern void func_020e84c4(N *, K *);
extern u32 Efx_ReadBg3ResourcePayload(N *, u32);

u32 Efx_ReadOrCreateResourcePayload(u32 a0)
{
    u32 a = a0;
    N *n;
    K k;

    MI_CpuCopy8((void *)a, &k, 4);
    a += 4;
    n = func_02036af4(&k);
    if (n != 0) {
        return Efx_ReadResourcePayloadByKind(n, a);
    }
    switch (k.b) {
    case 0x54:
        n = Mem_AllocByCategory(0x190, 0);
        func_02034c9c(n, &k);
        a = func_02034e48(n, a);
        break;
    case 0x52:
        n = Mem_AllocByCategory(0xc8, 0);
        func_02036cb0(n, &k);
        a = Efx_ReadTextureResourcePayload(n, a);
        break;
    case 0x50:
        n = Mem_AllocByCategory(0x28, 0);
        func_02033e38(n, &k);
        a = Efx_ReadSpriteResourcePayload(n, a);
        break;
    case 0x51:
        n = Mem_AllocByCategory(0x1c, 0);
        func_02037248(n, &k);
        a = func_020372e4(n, a);
        break;
    case 0x5b:
        n = Mem_AllocByCategory(0x24, 0);
        func_02040bc8(n, &k);
        a = Color_ReadTransferResourcePayload(n, a);
        break;
    case 0x5c:
        n = Mem_AllocByCategory(0x24, 0);
        func_02041a18(n, &k);
        a = Efx_ReadOamSpriteResourcePayload(n, a);
        break;
    case 0x5d:
        n = Mem_AllocByCategory(0x30, 0);
        func_020e84c4(n, &k);
        a = Efx_ReadBg3ResourcePayload(n, a);
        break;
    case 0x53:
    case 0x55:
    case 0x57:
    case 0x5a:
        break;
    default:
        return 0;
    }
    if (data_02128f1c->head == 0) {
        data_02128f1c->head = n;
        data_02128f1c->tail = n;
        n->prev = 0;
        n->next = 0;
    } else {
        data_02128f1c->tail->next = n;
        n->prev = data_02128f1c->tail;
        n->next = 0;
        data_02128f1c->tail = n;
    }
    data_02128f1c->h8++;
    return a;
}
