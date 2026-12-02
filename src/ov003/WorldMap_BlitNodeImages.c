#include "world_map_state.h"

typedef struct { s16 x; s16 y; s16 width; s16 height; s8 pixels[1]; } KakusiNodeImage;
typedef struct { u8 pad[0x10]; KakusiNodeImage *readBuffer; } FileReadBufferAccess;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } YieldCallbackAccess;
extern WorldMapState *gWorldMap;
extern const char gWorldMapKakusiNodePathFmt[];
extern s32 SaveData_GetFlag(u16 a);
extern void sprintf(void *buf, const char *fmt, s32 a);
extern FileReadBufferAccess *FileEntry_OpenAndRead(void *buf, s32 heapId);
extern s32 FileEntry_IsDone(FileReadBufferAccess *entry);
extern void FileEntry_Close(FileReadBufferAccess *slot);
extern void Mem_Free(void *ptr);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off
void WorldMap_BlitNodeImages(YieldCallbackAccess *yieldContext, s8 *pixelBuffer, s32 textureWidthPixels, s32 nodeId, s32 lastNodeId, void *pathBuffer)
{
    goto test;
body:
    if (gWorldMap->nodeDefinitions[nodeId].hiddenNode != 0 && SaveData_GetFlag(nodeId + 0x6a) != 0) {
        FileReadBufferAccess *nodeImageFile;
        KakusiNodeImage *nodeImage;
        s32 rowStride;
        s32 x;
        s8 *src;
        s32 y;
        sprintf(pathBuffer, gWorldMapKakusiNodePathFmt, nodeId);
        nodeImageFile = FileEntry_OpenAndRead(pathBuffer, 6);
        nodeImage = nodeImageFile->readBuffer;
        for (;;) {
            if (FileEntry_IsDone(nodeImageFile) != 0) {
                break;
            }
            yieldContext->yieldCallback(1);
        }
        FileEntry_Close(nodeImageFile);
        rowStride = textureWidthPixels / 2;
        y = 0;
        src = nodeImage->pixels;
        goto ytest;
ybody:
        {
            s32 rowStart;
            x = 0;
            rowStart = rowStride * (y + nodeImage->y) + nodeImage->x;
            goto xtest;
xbody:
            pixelBuffer[rowStart + x] = *src++;
            x++;
xtest:
            if (x < nodeImage->width) goto xbody;
        }
        y++;
ytest:
        if (y < nodeImage->height) goto ybody;
        Mem_Free(nodeImage);
    }
    nodeId++;
test:
    if (nodeId <= lastNodeId) goto body;
}
