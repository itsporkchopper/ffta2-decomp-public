#include "types.h"
#pragma opt_propagation off

extern s8 data_021277e7;
extern s8 data_021277e6;
extern s8 data_021277e5;
extern s32 data_021277ac;
extern s32 data_021277b0;
extern s32 data_021277b4;
extern s32 data_0212779c;
extern s32 data_02127798;
extern s32 data_02127794;
extern s32 data_021277e0;
extern s32 data_0212778c;
extern s32 data_021277ec;
extern s32 data_021277e8;
extern struct {
    u8 pad[0xc];
    u32 f0c;
} data_021277f0;
extern struct {
    u8 pad[0xc];
    u32 f0c;
} data_021277c0;
extern u8 *data_02127790;

extern s32 SND_RecvCommandReply(s32);
extern void func_02020928(void);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);
extern void FS_CloseFile(void *);
extern void func_0200c428(void *, u32);
extern void func_02020984(void);
extern void func_020201c0(void);
extern s32 _s32_div_f(s32, s32);
extern void func_02020288(u32);
extern void func_02009bf0(u32, u32);
extern void func_02009c58(u32, u32, u8 *, u32, u32, u32, u32, u32, u32, u32);
extern void func_02009bb0(u32, u32, u32, void (*)(void), u32);
extern void SND_StartTimer(u32, u32, u32, u32);
extern void func_020207b4(void);

void func_02020b68(u32 a)
{
    u32 s;
    s32 i;
    u32 v;
    s32 f;
    s32 k;
    s32 r4;
    u32 r5;

    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    if (data_021277e7 != 0) {
        func_02020928();
        s = SND_GetCurrentCommandTag();
        SND_FlushCommand(2);
        SND_WaitForCommandProc(s);
    }
    k = 0x1360f0;
    v = data_021277f0.f0c;
    f = 0;
    data_021277e6 = 0;
    data_021277b4 = k;
    data_021277ac = 0;
    data_021277b0 = 0;
    data_0212779c = 0;
    data_02127798 = 0;
    data_02127794 = 0;
    data_021277e0 = 0;
    data_0212778c = 0;
    if (v & 0x10) {
        f = 1;
    }
    if (f != 0) {
        FS_CloseFile(&data_021277f0);
    }
    func_0200c428(&data_021277f0, a);
    func_02020984();
    func_020201c0();
    data_021277ec = 0;
    data_021277e8 = 0;
    r4 = _s32_div_f(0xffb0ff, data_021277c0.f0c);
    r5 = ((u32)r4 << 11) >> 6;
    data_021277e7 = 1;
    func_02020288(0);
    func_02020288(1);
    func_02009bf0(3, 0);
    func_02009c58(1, 1, data_02127790 + 0x480, 1, 0, 0x400, 0x7f, 0, r4, 0);
    func_02009c58(0, 1, data_02127790 + 0x1480, 1, 0, 0x400, 0x7f, 0, r4, 0x7f);
    data_021277e5 = 0;
    func_02009bb0(0, r5, r5, func_020207b4, 0);
    SND_StartTimer(3, 0, 1, 0);
    SND_FlushCommand(0);
}
