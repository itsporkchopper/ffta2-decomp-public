#include "types.h"
typedef struct {
    u8 resourceGroupTypeIndex; u8 b1; u8 f2_0 : 1; u8 f2_1 : 1; u8 borrowsNodeAndElementBlocks : 1; u8 pad2 : 5; u8 usesBoundResourceBlocks : 1; u8 pad3 : 7;
    u8 pad[0x23c - 4];
    u8 *packedNodeBlock; u8 *packedElementBlock; u8 *packedTransformBlock; u8 *packedSequenceBlock;
} EfxResourceGroupBlockView;
extern const char gEfxVersion10Magic[];
extern const char gEfxVersion9Magic[];
extern const char gEfxVersion8Magic[];
extern s32 gEfxParseVersion;
extern EfxResourceGroupBlockView *gEfxCurrentResourceGroup;
extern u32 gEfxResourceRelocationBaseScratch;
extern s32 strcmp(const char *a, const char *b);
extern u8 *Mem_AllocByCategory(s32 signedByteCount, s32 allocationCategory);
extern void Efx_ParseResourceChunk(u8 *chunkHeader, s32 chunkByteCount);
extern void MI_CpuCopy8(u8 *src, u8 *dst, s32 byteCount);
extern void MI_CpuFill8(u8 *dst, s32 fillValue, s32 byteCount);
extern void EfxNodeResource_Bind(u8 *packedRecord, s32 payloadByteCount);
extern void EfxElementResource_Bind(u8 *packedRecord, s32 payloadByteCount);
extern void EfxTransformResource_Bind(u8 *packedRecord, s32 payloadByteCount);
extern void EfxSequenceResource_BindDescriptor(u8 *packedDescriptor);
extern void EfxSequenceResource_BindCommandDescriptor(u8 *packedCommandDescriptor, s32 sourceByteCount);
extern void EfxSequenceResource_BindCommandEntry(u8 *packedCommandEntry, s32 sourceByteCount);

#pragma opt_lifetimes off
s32 Efx_ParseResource(u8 *resourceData, s32 sizeBytes)
{
    u8 *chunk;
    u8 *resourceEnd;
    u8 *r6;
    s32 len;
    s32 r8;
    u8 *chunkHeader;
    s32 blockBytes;
    s32 sourceSpanBytes;
    s32 t;
    EfxResourceGroupBlockView *resourceGroup;

    if (strcmp((const char *)resourceData, gEfxVersion10Magic) == 0) {
        gEfxParseVersion = 10;
    } else if (strcmp((const char *)resourceData, gEfxVersion9Magic) == 0) {
        gEfxParseVersion = 9;
    } else if (strcmp((const char *)resourceData, gEfxVersion8Magic) == 0) {
        gEfxParseVersion = 8;
    } else {
        gEfxParseVersion = 10;
        return 0;
    }
    chunk = resourceData + 0x10;
    resourceEnd = resourceData + sizeBytes;
    gEfxCurrentResourceGroup->usesBoundResourceBlocks = 0;
    resourceGroup = gEfxCurrentResourceGroup;
    if (resourceGroup->resourceGroupTypeIndex < 4 && resourceGroup->resourceGroupTypeIndex != 1 && resourceGroup->resourceGroupTypeIndex != 3) {
        resourceGroup->usesBoundResourceBlocks = 1;
    }
    goto cond;
body:
    chunkHeader = chunk + 4;
    len = *(s32 *)chunk;
    if (*(u16 *)chunkHeader == 0x100 && gEfxCurrentResourceGroup->usesBoundResourceBlocks) {
        resourceGroup = gEfxCurrentResourceGroup;
        switch (*(u16 *)(chunkHeader + 2)) {
        case 0x800:
            goto t8;
        b8:
            chunkHeader += len;
            len = *(s32 *)(chunkHeader - 4);
            if (chunkHeader - 4 == resourceEnd) goto x8;
        t8:
            if (*(u16 *)(chunkHeader + 2) == 0x800) goto b8;
        x8:
            blockBytes = (chunkHeader - chunk) - 4;
            if (resourceGroup->borrowsNodeAndElementBlocks) {
                resourceGroup->packedNodeBlock = chunk;
            } else {
                gEfxCurrentResourceGroup->packedNodeBlock = Mem_AllocByCategory(blockBytes, 0);
                MI_CpuCopy8(chunk, gEfxCurrentResourceGroup->packedNodeBlock, (blockBytes / 16) * 16);
            }
            r6 = gEfxCurrentResourceGroup->packedNodeBlock;
            chunkHeader = r6 + 4;
            r8 = *(s32 *)r6;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            len = (s32)(r6 + blockBytes);
            goto tt8;
        bb8:
            EfxNodeResource_Bind(r6 + 0xc, r8 - 0x10);
            r6 += r8;
            r8 = *(s32 *)r6;
            chunkHeader = r6 + 4;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            if (r6 == (u8 *)len) goto xx8;
        tt8:
            if (*(u16 *)(chunkHeader + 2) == 0x800) goto bb8;
        xx8:
            len = blockBytes;
            goto adv;
        case 0xa00:
            goto ta;
        ba:
            chunkHeader += len;
            len = *(s32 *)(chunkHeader - 4);
            if (chunkHeader - 4 == resourceEnd) goto xa;
        ta:
            if (*(u16 *)(chunkHeader + 2) == 0xa00) goto ba;
        xa:
            blockBytes = (chunkHeader - chunk) - 4;
            if (resourceGroup->borrowsNodeAndElementBlocks) {
                resourceGroup->packedElementBlock = chunk;
            } else {
                gEfxCurrentResourceGroup->packedElementBlock = Mem_AllocByCategory(blockBytes, 0);
                MI_CpuCopy8(chunk, gEfxCurrentResourceGroup->packedElementBlock, (blockBytes / 16) * 16);
            }
            r6 = gEfxCurrentResourceGroup->packedElementBlock;
            chunkHeader = r6 + 4;
            r8 = *(s32 *)r6;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            len = (s32)(r6 + blockBytes);
            goto tta;
        bba:
            EfxElementResource_Bind(r6 + 0xc, r8 - 0x10);
            r6 += r8;
            r8 = *(s32 *)r6;
            chunkHeader = r6 + 4;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            if (r6 == (u8 *)len) goto xxa;
        tta:
            if (*(u16 *)(chunkHeader + 2) == 0xa00) goto bba;
        xxa:
            len = blockBytes;
            goto adv;
        case 0x700:
            goto t7;
        b7:
            chunkHeader += len;
            len = *(s32 *)(chunkHeader - 4);
            if (chunkHeader - 4 == resourceEnd) goto x7;
        t7:
            if (*(u16 *)(chunkHeader + 2) == 0x700) goto b7;
        x7:
            blockBytes = (chunkHeader - chunk) - 4;
            gEfxCurrentResourceGroup->packedTransformBlock = Mem_AllocByCategory(blockBytes, 0);
            MI_CpuCopy8(chunk, gEfxCurrentResourceGroup->packedTransformBlock, (blockBytes / 16) * 16);
            r6 = gEfxCurrentResourceGroup->packedTransformBlock;
            chunkHeader = r6 + 4;
            r8 = *(s32 *)r6;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            len = (s32)(r6 + blockBytes);
            goto tt7;
        bb7:
            EfxTransformResource_Bind(r6 + 0xc, r8 - 0x10);
            r6 += r8;
            r8 = *(s32 *)r6;
            chunkHeader = r6 + 4;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            if (r6 == (u8 *)len) goto xx7;
        tt7:
            if (*(u16 *)(chunkHeader + 2) == 0x700) goto bb7;
        xx7:
            len = blockBytes;
            goto adv;
        case 0x600:
        case 0x610:
        case 0x620:
            blockBytes = 0;
            sourceSpanBytes = 0;
            r6 = (u8 *)len;
            goto c1;
        b1:
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600) {
                blockBytes += 0x7c;
            } else if (t == 0x610) {
                t = chunkHeader[0xf];
                if (t == 0) t = 0x10;
                blockBytes += 0x64 - (0x10 - t) * 4;
            } else {
                blockBytes += len;
            }
            chunkHeader += len;
            sourceSpanBytes += len;
            len = *(s32 *)(chunkHeader - 4);
            if (chunkHeader - 4 == resourceEnd) goto d1;
        c1:
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b1;
        d1:
            gEfxCurrentResourceGroup->packedSequenceBlock = Mem_AllocByCategory(blockBytes, 0);
            len = (s32)r6;
            chunkHeader = chunk + 4;
            r8 = 0;
            r6 = gEfxCurrentResourceGroup->packedSequenceBlock;
            goto c2;
        b2:
            MI_CpuCopy8(chunkHeader - 4, r6, (len / 16) * 16);
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600) {
                MI_CpuFill8(r6 + len, r8, 0x7c - len);
                r6 += 0x7c;
            } else if (t == 0x610) {
                t = r6[0x13];
                if (t == 0) t = 0x10;
                r6 += 0x64 - (0x10 - t) * 4;
            } else {
                r6 += len;
            }
            chunkHeader += len;
            len = *(s32 *)(chunkHeader - 4);
            if (chunkHeader - 4 == resourceEnd) goto d2;
        c2:
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b2;
        d2:
            r6 = gEfxCurrentResourceGroup->packedSequenceBlock;
            chunkHeader = r6 + 4;
            r8 = *(s32 *)r6;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            len = (s32)(r6 + blockBytes);
            goto c3;
        b3:
            if (t == 0x600) {
                EfxSequenceResource_BindDescriptor(r6 + 0xc);
                r6 += 0x7c;
            } else if (t == 0x610) {
                EfxSequenceResource_BindCommandDescriptor(r6 + 0xc, r8 - 0x10);
                t = r6[0x13];
                if (t == 0) t = 0x10;
                r6 += 0x64 - (0x10 - t) * 4;
            } else {
                EfxSequenceResource_BindCommandEntry(r6 + 0xc, r8 - 0x10);
                r6 += r8;
            }
            chunkHeader = r6 + 4;
            r8 = *(s32 *)r6;
            gEfxResourceRelocationBaseScratch = *(u32 *)(chunkHeader + 4);
            if (r6 == (u8 *)len) goto d3;
        c3:
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b3;
        d3:
            len = sourceSpanBytes;
            goto adv;
        default:
            Efx_ParseResourceChunk(chunk + 4, len - 4);
            break;
        }
    } else {
        Efx_ParseResourceChunk(chunk + 4, len - 4);
    }
adv:
    chunk += len;
cond:
    if (resourceEnd != chunk) goto body;
    gEfxParseVersion = 10;
    return 1;
}
