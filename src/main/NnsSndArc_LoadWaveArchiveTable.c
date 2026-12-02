#include "types.h"

typedef struct {
    u8 headerPrefix[0x38];
    s32 waveCount;
} NnsWaveArchiveHeader;

typedef char NnsWaveArchiveHeaderSizeCheck[(sizeof(NnsWaveArchiveHeader) == 0x3c) ? 1 : -1];

NnsWaveArchiveHeader gNnsWaveArchiveHeaderScratch;
extern u8 gNnsCurrentSoundArchive[];

extern u32 NNS_SndArcGetFileAddress(u32 idx);
extern u32 NNS_SndArcReadFile(u32 idx, void *buf, u32 count, u32 off);
extern u32 NNS_SndArcGetCurrent(void);
extern u32 NNS_SndHeapAlloc(u32 heap, u32 sizeBytes, void *callback, u32 data1, u32 data2);
extern void MI_CpuCopy8(void *a, void *b, u32 c);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern void DC_StoreRange(void *a, u32 b);
extern void NNS_SndArcSetFileAddress(u32 idx, void *fileAddress);
extern void NnsSndArc_DisposeWaveArchiveTable(void);

typedef struct { u8 pad[0x38]; s32 waveCount; u32 waveTable[1]; } B;


B *NnsSndArc_LoadWaveArchiveTable(u32 fileId, u32 heap, u32 setAddress)
{
    u32 tableBytes;
    B *waveArc;
    u32 offsetTableBytes;
    u32 ownerArchive;
    u32 bytesRead;
    waveArc = (B *)NNS_SndArcGetFileAddress(fileId);
    if (waveArc == 0) {
        if (NNS_SndArcReadFile(fileId, gNnsCurrentSoundArchive + 4, 0x3c, 0) != 0x3c) {
            return 0;
        }
        offsetTableBytes = gNnsWaveArchiveHeaderScratch.waveCount * 4;
        tableBytes = offsetTableBytes * 2;
        if (heap == 0) {
            return 0;
        }
        if (setAddress == 0) {
            ownerArchive = 0;
        } else {
            ownerArchive = NNS_SndArcGetCurrent();
        }
        waveArc = (B *)NNS_SndHeapAlloc(heap, tableBytes + 0x5c, (void *)NnsSndArc_DisposeWaveArchiveTable, ownerArchive, fileId);
        if (waveArc == 0) {
            return 0;
        }
        bytesRead = NNS_SndArcReadFile(fileId, waveArc, offsetTableBytes + 0x3c, 0);
        if (bytesRead != offsetTableBytes + 0x3c) {
            return 0;
        }
        MI_CpuCopy8(waveArc->waveTable, waveArc->waveTable + waveArc->waveCount, offsetTableBytes);
        MI_CpuFill8(waveArc->waveTable, 0, offsetTableBytes);
        DC_StoreRange(waveArc, tableBytes + 0x3c);
        if (setAddress != 0) {
            NNS_SndArcSetFileAddress(fileId, waveArc);
        }
    }
    return waveArc;
}
