#include "types.h"

extern s8 data_021277e7;
extern s32 data_021277ac;
extern s32 data_021277a8;
extern s32 data_021277a0;
extern s32 data_021277a4;
extern s32 data_021277b4;
extern s32 data_021277b0;
extern s32 SND_RecvCommandReply(s32);
extern void func_02009c30(s32, s32, s32);
extern u32 SND_FlushCommand(u32);

void AudioStream_UpdateVolumeFade(void)
{
    s32 n;
    s32 i;

    if (data_021277e7 == 0) {
        return;
    }
    n = data_021277ac;
    if (n > 0) {
        n = n - 1;
        data_021277ac = n;
        if (n > 0) {
            s32 base = data_021277a8;
            data_021277b4 = base + ((data_021277a0 - n) * (data_021277a4 - base)) / data_021277a0;
        } else {
            data_021277b4 = data_021277a4;
        }
    }
    if (data_021277b0 == data_021277b4) {
        return;
    }
    data_021277b0 = data_021277b4;
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    func_02009c30(3, data_021277b4 / 10000, 0);
    SND_FlushCommand(0);
}
