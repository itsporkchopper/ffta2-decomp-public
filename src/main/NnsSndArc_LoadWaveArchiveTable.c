#include "types.h"

extern struct { u8 pad[0x38]; s32 w38; } data_02124d74;
extern u8 data_02124d70[];

extern u32 NNS_SndArcGetFileAddress(u32 a);
extern u32 NNS_SndArcReadFile(u32 a, void *b, u32 c, u32 d);
extern u32 NNS_SndArcGetCurrent(void);
extern u32 NNS_SndHeapAlloc(u32 a, u32 b, void *c, u32 d, u32 e);
extern void MI_CpuCopy8(void *a, void *b, u32 c);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern void DC_StoreRange(void *a, u32 b);
extern void NNS_SndArcSetFileAddress(u32 a, void *b);
extern void func_0201cd00(void);

typedef struct { u8 pad[0x38]; s32 w38; u32 body[1]; } B;


B *NnsSndArc_LoadWaveArchiveTable(u32 a, u32 b, u32 c)
{
    u32 r4;
    B *r5;
    u32 r6;
    u32 r3;
    u32 x;
    r5 = (B *)NNS_SndArcGetFileAddress(a);
    if (r5 == 0) {
        if (NNS_SndArcReadFile(a, data_02124d70 + 4, 0x3c, 0) != 0x3c) {
            return 0;
        }
        r6 = data_02124d74.w38 * 4;
        r4 = r6 * 2;
        if (b == 0) {
            return 0;
        }
        if (c == 0) {
            r3 = 0;
        } else {
            r3 = NNS_SndArcGetCurrent();
        }
        r5 = (B *)NNS_SndHeapAlloc(b, r4 + 0x5c, (void *)func_0201cd00, r3, a);
        if (r5 == 0) {
            return 0;
        }
        x = NNS_SndArcReadFile(a, r5, r6 + 0x3c, 0);
        if (x != r6 + 0x3c) {
            return 0;
        }
        MI_CpuCopy8(r5->body, r5->body + r5->w38, r6);
        MI_CpuFill8(r5->body, 0, r6);
        DC_StoreRange(r5, r4 + 0x3c);
        if (c != 0) {
            NNS_SndArcSetFileAddress(a, r5);
        }
    }
    return r5;
}
