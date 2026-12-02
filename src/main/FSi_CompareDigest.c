#include "types.h"

typedef struct { const u8 *key; u32 keyLength; } FsOverlayDigestKeyState;

extern const u8 gFsOverlayDefaultDigestKey[];
FsOverlayDigestKeyState gFsOverlayDigestKeyState = { gFsOverlayDefaultDigestKey, 64 };
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(const void *, void *, u32);
extern void DGT_Hash2CalcHmac(void *, void *, s32, void *, s32);

BOOL FSi_CompareDigest(u8 *expectedDigest, u32 data, u32 dataSize)
{
    u32 computedDigest[5];
    u8 keyBuffer[0x40];
    u32 byteOffset;
    u32 *computedWord;

    MI_CpuFill8(computedDigest, 0, 0x14);
    MI_CpuCopy8(gFsOverlayDigestKeyState.key, keyBuffer, gFsOverlayDigestKeyState.keyLength);
    DGT_Hash2CalcHmac(computedDigest, (void *)data, (s32)dataSize, keyBuffer, (s32)gFsOverlayDigestKeyState.keyLength);
    computedWord = computedDigest;
    byteOffset = 0;
    do {
        if (*computedWord != *(u32 *)(expectedDigest + byteOffset)) {
            break;
        }
        byteOffset += 4;
        computedWord++;
    } while (byteOffset < 0x14);
    return byteOffset == 0x14;
}

const u8 gFsOverlayDefaultDigestKey[64] = {
    0x21, 0x06, 0xc0, 0xde, 0xba, 0x98, 0xce, 0x3f,
    0xa6, 0x92, 0xe3, 0x9d, 0x46, 0xf2, 0xed, 0x01,
    0x76, 0xe3, 0xcc, 0x08, 0x56, 0x23, 0x63, 0xfa,
    0xca, 0xd4, 0xec, 0xdf, 0x9a, 0x62, 0x78, 0x34,
    0x8f, 0x6d, 0x63, 0x3c, 0xfe, 0x22, 0xca, 0x92,
    0x20, 0x88, 0x97, 0x23, 0xd2, 0xcf, 0xae, 0xc2,
    0x32, 0x67, 0x8d, 0xfe, 0xca, 0x83, 0x64, 0x98,
    0xac, 0xfd, 0x3e, 0x37, 0x87, 0x46, 0x58, 0x24,
};
