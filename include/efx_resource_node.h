#ifndef EFX_RESOURCE_NODE_H
#define EFX_RESOURCE_NODE_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    s16 resourceKeyId;
    s8 resourceKind, resourceId;
} EfxResourceKey;
SYSTEM_DATA_ASSERT_SIZE(EfxResourceKey, 4);

typedef struct EfxResourceNode {
    struct EfxResourceNode *next, *prev;
    u32 pad08;
    EfxResourceKey key;
} EfxResourceNode;
SYSTEM_DATA_ASSERT_SIZE(EfxResourceNode, 0x10);

typedef struct {
    EfxResourceNode *head, *tail;
    u16 appendedNodeCount;
    u16 pad0a;
} EfxResourceNodeList;
SYSTEM_DATA_ASSERT_SIZE(EfxResourceNodeList, 0xc);

extern EfxResourceNodeList *gEfxCurrentResourceNodeListPointerStorage;

EfxResourceNode *Efx_FindResourceNodeByKey(EfxResourceKey *resourceKey);
EfxResourceNode *Efx_FindResourceNodeByKeyParts(s32 resourceKeyId, s32 resourceKind, s32 resourceId);
void Efx_DestroyResourceNode(EfxResourceNode *resourceNode);
void Efx_UnlinkAndDestroyResourceNode(EfxResourceNode *node);
u8 *Efx_ReadResourcePayloadByKind(EfxResourceNode *resourceNode, u8 *payloadCursor);

void Efx_UnlinkAndDestroyResourceByKey(EfxResourceKey *resourceKey);
u8 *Efx_ReadOrCreateResourcePayload(u8 *chunkBody);

struct EfxMeshPayloadAccessView;
struct EfxTexturePayloadAccessView;
struct EfxSpritePayloadReadView;
struct EfxSpriteSequenceResource;
struct TransferResourceDescriptor;
struct EfxOamSpriteResourcePayloadView;
struct EfxBg3PayloadReadView;

u8 *Efx_ReadMeshResourcePayload(struct EfxMeshPayloadAccessView *resource, u8 *payloadCursor);
u8 *Efx_ReadTextureResourcePayload(struct EfxTexturePayloadAccessView *resource, s8 *payloadCursor);
s32 Efx_GetTextureDimensionExponent(s32 textureDimension);
u8 *Efx_ReadSpriteResourcePayload(struct EfxSpritePayloadReadView *resource, u8 *payloadCursor);
u8 *Efx_ReadSpriteSequenceResourcePayload(struct EfxSpriteSequenceResource *resource, u8 *payloadCursor);
u8 *Color_ReadTransferResourcePayload(struct TransferResourceDescriptor *resource, u8 *payloadCursor);
u8 *Efx_ReadOamSpriteResourcePayload(struct EfxOamSpriteResourcePayloadView *resource, u8 *payloadCursor);
u8 *Efx_ReadBg3ResourcePayload(struct EfxBg3PayloadReadView *resource, u8 *payloadCursor);

struct EfxMeshResourceDescriptorAccessView;
struct EfxTextureDescriptorInitializationView;
struct EfxSpriteDescriptorInitializationView;
struct EfxSpriteSequenceDescriptorInitializationView;
struct TransferResourceInitializationView;
struct EfxOamSpriteResourceView;
struct EfxBg3PayloadInitializationView;

void Efx_InitializeMeshResourceDescriptor(struct EfxMeshResourceDescriptorAccessView *resource, EfxResourceKey *resourceKey);
void Efx_InitializeTextureResourceDescriptor(struct EfxTextureDescriptorInitializationView *resource, EfxResourceKey *resourceKey);
void Efx_InitializeSpriteResourceDescriptor(struct EfxSpriteDescriptorInitializationView *resource, EfxResourceKey *resourceKey);
void Efx_InitializeSpriteSequenceResourceDescriptor(struct EfxSpriteSequenceDescriptorInitializationView *resource, EfxResourceKey *resourceKey);
void Color_InitializeTransferResourceDescriptor(struct TransferResourceInitializationView *resource, EfxResourceKey *resourceKey);
void Efx_InitializeOamSpriteResourceDescriptor(struct EfxOamSpriteResourceView *resource, EfxResourceKey *resourceKey);
void Efx_InitializeBg3PayloadState(struct EfxBg3PayloadInitializationView *resource, EfxResourceKey *resourceKey);

#endif
