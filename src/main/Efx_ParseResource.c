#include "efx_packed_resource.h"
#include "efx_resource_relocation_scratch.h"
#include "efx_resource_group.h"

extern const char gEfxVersion10Magic[];
extern const char gEfxVersion9Magic[];
extern const char gEfxVersion8Magic[];
s32 gEfxParseVersion = 10;
extern s32 strcmp(const char *a, const char *b);
extern u8 *Mem_AllocByCategory(s32 signedByteCount, s32 allocationCategory);
extern void MI_CpuCopy8(u8 *src, u8 *dst, s32 byteCount);
extern void MI_CpuFill8(u8 *dst, s32 fillValue, s32 byteCount);
extern u8 *EfxSequenceResource_BindDescriptor(u8 *packedDescriptor);
extern u8 *EfxSequenceResource_BindCommandDescriptor(u8 *packedCommandDescriptor, s32 sourceByteCount);
extern u8 *EfxSequenceResource_BindCommandEntry(u8 *packedCommandEntry, s32 sourceByteCount);

#ifdef __MWERKS__
#define ReadFollowingChunkLength(nextChunk, resourceEnd) (*(s32 *)(nextChunk))
#else
static inline s32 ReadFollowingChunkLength(u8 *nextChunk, u8 *resourceEnd)
{
    return nextChunk == resourceEnd ? 0 : *(s32 *)nextChunk;
}
#endif

#pragma opt_lifetimes off
s32 Efx_ParseResource(u8 *resourceData, s32 sizeBytes)
{
    u8 *chunk;
    u8 *resourceEnd;
    u8 *recordCursor;
    s32 len;
    s32 r8;
    u8 *chunkHeader;
    s32 blockBytes;
    s32 sourceSpanBytes;
    s32 t;
    EfxResourceGroup *resourceGroup;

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
    if (resourceGroup->typeIndex < 4 && resourceGroup->typeIndex != 1 && resourceGroup->typeIndex != 3) {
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
            len = ReadFollowingChunkLength(chunkHeader - 4, resourceEnd);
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
            recordCursor = gEfxCurrentResourceGroup->packedNodeBlock;
            chunkHeader = recordCursor + 4;
            r8 = *(s32 *)recordCursor;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            len = (s32)(recordCursor + blockBytes);
            goto tt8;
        bb8:
            EfxNodeResource_Bind((EfxPackedResourceHeader *)(recordCursor + 0xc), r8 - 0x10);
            recordCursor += r8;
            r8 = *(s32 *)recordCursor;
            chunkHeader = recordCursor + 4;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            if (recordCursor == (u8 *)len) goto xx8;
        tt8:
            if (*(u16 *)(chunkHeader + 2) == 0x800) goto bb8;
        xx8:
            len = blockBytes;
            goto adv;
        case 0xa00:
            goto ta;
        ba:
            chunkHeader += len;
            len = ReadFollowingChunkLength(chunkHeader - 4, resourceEnd);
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
            recordCursor = gEfxCurrentResourceGroup->packedElementBlock;
            chunkHeader = recordCursor + 4;
            r8 = *(s32 *)recordCursor;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            len = (s32)(recordCursor + blockBytes);
            goto tta;
        bba:
            EfxElementResource_Bind((EfxPackedResourceHeader *)(recordCursor + 0xc), r8 - 0x10);
            recordCursor += r8;
            r8 = *(s32 *)recordCursor;
            chunkHeader = recordCursor + 4;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            if (recordCursor == (u8 *)len) goto xxa;
        tta:
            if (*(u16 *)(chunkHeader + 2) == 0xa00) goto bba;
        xxa:
            len = blockBytes;
            goto adv;
        case 0x700:
            goto t7;
        b7:
            chunkHeader += len;
            len = ReadFollowingChunkLength(chunkHeader - 4, resourceEnd);
            if (chunkHeader - 4 == resourceEnd) goto x7;
        t7:
            if (*(u16 *)(chunkHeader + 2) == 0x700) goto b7;
        x7:
            blockBytes = (chunkHeader - chunk) - 4;
            gEfxCurrentResourceGroup->packedTransformBlock = Mem_AllocByCategory(blockBytes, 0);
            MI_CpuCopy8(chunk, gEfxCurrentResourceGroup->packedTransformBlock, (blockBytes / 16) * 16);
            recordCursor = gEfxCurrentResourceGroup->packedTransformBlock;
            chunkHeader = recordCursor + 4;
            r8 = *(s32 *)recordCursor;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            len = (s32)(recordCursor + blockBytes);
            goto tt7;
        bb7:
            EfxTransformResource_Bind((EfxPackedResourceHeader *)(recordCursor + 0xc), r8 - 0x10);
            recordCursor += r8;
            r8 = *(s32 *)recordCursor;
            chunkHeader = recordCursor + 4;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            if (recordCursor == (u8 *)len) goto xx7;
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
            recordCursor = (u8 *)len;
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
            len = ReadFollowingChunkLength(chunkHeader - 4, resourceEnd);
            if (chunkHeader - 4 == resourceEnd) goto d1;
        c1:
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b1;
        d1:
            gEfxCurrentResourceGroup->packedSequenceBlock = Mem_AllocByCategory(blockBytes, 0);
            len = (s32)recordCursor;
            chunkHeader = chunk + 4;
            r8 = 0;
            recordCursor = gEfxCurrentResourceGroup->packedSequenceBlock;
            goto c2;
        b2:
            MI_CpuCopy8(chunkHeader - 4, recordCursor, (len / 16) * 16);
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600) {
                MI_CpuFill8(recordCursor + len, r8, 0x7c - len);
                recordCursor += 0x7c;
            } else if (t == 0x610) {
                t = recordCursor[0x13];
                if (t == 0) t = 0x10;
                recordCursor += 0x64 - (0x10 - t) * 4;
            } else {
                recordCursor += len;
            }
            chunkHeader += len;
            len = ReadFollowingChunkLength(chunkHeader - 4, resourceEnd);
            if (chunkHeader - 4 == resourceEnd) goto d2;
        c2:
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b2;
        d2:
            recordCursor = gEfxCurrentResourceGroup->packedSequenceBlock;
            chunkHeader = recordCursor + 4;
            r8 = *(s32 *)recordCursor;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            len = (s32)(recordCursor + blockBytes);
            goto c3;
        b3:
            if (t == 0x600) {
                EfxSequenceResource_BindDescriptor(recordCursor + 0xc);
                recordCursor += 0x7c;
            } else if (t == 0x610) {
                EfxSequenceResource_BindCommandDescriptor(recordCursor + 0xc, r8 - 0x10);
                t = recordCursor[0x13];
                if (t == 0) t = 0x10;
                recordCursor += 0x64 - (0x10 - t) * 4;
            } else {
                EfxSequenceResource_BindCommandEntry(recordCursor + 0xc, r8 - 0x10);
                recordCursor += r8;
            }
            chunkHeader = recordCursor + 4;
            r8 = *(s32 *)recordCursor;
            gEfxResourceRelocationBaseScratch.relocationBase = *(u32 *)(chunkHeader + 4);
            if (recordCursor == (u8 *)len) goto d3;
        c3:
            t = *(u16 *)(chunkHeader + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b3;
        d3:
            len = sourceSpanBytes;
            goto adv;
        default:
            Efx_ParseResourceChunk((EfxResourceChunkHeader *)(chunk + 4), len - 4);
            break;
        }
    } else {
        Efx_ParseResourceChunk((EfxResourceChunkHeader *)(chunk + 4), len - 4);
    }
adv:
    chunk += len;
cond:
    if (resourceEnd != chunk) goto body;
    gEfxParseVersion = 10;
    return 1;
}
