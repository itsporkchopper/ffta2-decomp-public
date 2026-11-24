#include "types.h"

extern s32 gAudioStreamCompressedChunkSize;
extern s32 gAudioStreamRemainingBytes;
extern u8 gAudioStreamFile[];
extern u8 *gAudioStreamBuffer;
extern u8 gAudioStreamImaDecoder1[];
extern u8 gAudioStreamImaDecoder0[];

extern s32 FS_ReadFile(u8 *o, u8 *p, s32 n);
extern void OS_Terminate(void);
extern void AudioStream_DecodeStereoImaChunk(u8 *a, u8 *b, u8 *c, u8 *d, u8 *e);

void AudioStream_ReadDecodeChunk(void)
{
    s32 bytesRead;
    s32 readSize;
    s32 chunkSize = gAudioStreamCompressedChunkSize;
    readSize = gAudioStreamRemainingBytes;
    if (readSize >= chunkSize) {
        readSize = chunkSize;
    }
    bytesRead = FS_ReadFile(gAudioStreamFile, gAudioStreamBuffer, readSize);
    if (bytesRead == -1) {
        OS_Terminate();
        return;
    }
    AudioStream_DecodeStereoImaChunk(gAudioStreamBuffer, (u8 *)(*(u32 *)&gAudioStreamBuffer + 0x2c80), (u8 *)(*(u32 *)&gAudioStreamBuffer + 0x2480), gAudioStreamImaDecoder0, gAudioStreamImaDecoder1);
    gAudioStreamRemainingBytes -= bytesRead;
}
