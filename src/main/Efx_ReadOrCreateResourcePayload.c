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

extern G *gEfxCurrentResourceNodeListPointerStorage;
extern void MI_CpuCopy8(void *, void *, u32);
extern N *Efx_FindResourceNodeByKey(K *);
extern u32 Efx_ReadResourcePayloadByKind(N *, u32);
extern N *Mem_AllocByCategory(u32, u32);
extern void Efx_InitializeMeshResourceDescriptor(N *, K *);
extern u32 Efx_ReadMeshResourcePayload(N *, u32);
extern void Efx_InitializeTextureResourceDescriptor(N *, K *);
extern u32 Efx_ReadTextureResourcePayload(N *, u32);
extern void Efx_InitializeSpriteResourceDescriptor(N *, K *);
extern u32 Efx_ReadSpriteResourcePayload(N *, u32);
extern void Efx_InitializeSpriteSequenceResourceDescriptor(N *, K *);
extern u32 Efx_ReadSpriteSequenceResourcePayload(N *, u32);
extern void Color_InitializeTransferResourceDescriptor(N *, K *);
extern u32 Color_ReadTransferResourcePayload(N *, u32);
extern void Efx_InitializeOamSpriteResourceDescriptor(N *, K *);
extern u32 Efx_ReadOamSpriteResourcePayload(N *, u32);
extern void Efx_InitializeBg3PayloadState(N *, K *);
extern u32 Efx_ReadBg3ResourcePayload(N *, u32);

u32 Efx_ReadOrCreateResourcePayload(u32 a0)
{
    u32 a = a0;
    N *n;
    K k;

    MI_CpuCopy8((void *)a, &k, 4);
    a += 4;
    n = Efx_FindResourceNodeByKey(&k);
    if (n != 0) {
        return Efx_ReadResourcePayloadByKind(n, a);
    }
    switch (k.b) {
    case 0x54:
        n = Mem_AllocByCategory(0x190, 0);
        Efx_InitializeMeshResourceDescriptor(n, &k);
        a = Efx_ReadMeshResourcePayload(n, a);
        break;
    case 0x52:
        n = Mem_AllocByCategory(0xc8, 0);
        Efx_InitializeTextureResourceDescriptor(n, &k);
        a = Efx_ReadTextureResourcePayload(n, a);
        break;
    case 0x50:
        n = Mem_AllocByCategory(0x28, 0);
        Efx_InitializeSpriteResourceDescriptor(n, &k);
        a = Efx_ReadSpriteResourcePayload(n, a);
        break;
    case 0x51:
        n = Mem_AllocByCategory(0x1c, 0);
        Efx_InitializeSpriteSequenceResourceDescriptor(n, &k);
        a = Efx_ReadSpriteSequenceResourcePayload(n, a);
        break;
    case 0x5b:
        n = Mem_AllocByCategory(0x24, 0);
        Color_InitializeTransferResourceDescriptor(n, &k);
        a = Color_ReadTransferResourcePayload(n, a);
        break;
    case 0x5c:
        n = Mem_AllocByCategory(0x24, 0);
        Efx_InitializeOamSpriteResourceDescriptor(n, &k);
        a = Efx_ReadOamSpriteResourcePayload(n, a);
        break;
    case 0x5d:
        n = Mem_AllocByCategory(0x30, 0);
        Efx_InitializeBg3PayloadState(n, &k);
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
    if (gEfxCurrentResourceNodeListPointerStorage->head == 0) {
        gEfxCurrentResourceNodeListPointerStorage->head = n;
        gEfxCurrentResourceNodeListPointerStorage->tail = n;
        n->prev = 0;
        n->next = 0;
    } else {
        gEfxCurrentResourceNodeListPointerStorage->tail->next = n;
        n->prev = gEfxCurrentResourceNodeListPointerStorage->tail;
        n->next = 0;
        gEfxCurrentResourceNodeListPointerStorage->tail = n;
    }
    gEfxCurrentResourceNodeListPointerStorage->h8++;
    return a;
}
